// AMailReadingState: the messages of a folder.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"
#include "PGUIButton.h"
#include "TMath.h"
#include "PGUISliderBar.h"
#include "AParkEventSystem.h"
#include "AParkEvent.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AGUISystem.h"
#include "PGUIListBox.h"
#include "PGUIItemChangeEvent.h"
#include "TGUIValueChangeEvent.h"
#include "TGUIScreen.h"
#include "TLString.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool AMailReadingState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    AParkEventSystem* eventSystem = AParkEventSystem::GetParkEventSystem();
    switch (command)
    {
    case 8:
        RemoveSelf();
        return true;
    case 7:
    case 0x84:
    case 0x93:
    {
        AParkEvent::ActionType type;
        if (m_pFolder && m_pEvent && m_pEvent->CanDoAction(type))
        {
            PlayTransitionSound(3);
            AParkEvent* event = m_pEvent;
            RemoveSelf();
            event->DoAction();
        }
        return true;
    }
    case 0x1C:
    case 0x1F:
        if (m_pFolder && m_pEvent && m_pEvent->Prev() && m_pEvent->Prev() != m_pFolder->m_oEvents.End())
        {
            PlayTransitionSound(0);
            m_pEvent = m_pEvent->Prev();
            m_pPreviousEvent = m_pEvent->Prev();
            UpdateMessage();
        }
        return true;
    case 0x1B:
    case 0x20:
        if (m_pFolder && m_pEvent && m_pEvent->Next() && m_pEvent->Next() != m_pFolder->m_oEvents.End())
        {
            PlayTransitionSound(0);
            m_pEvent = m_pEvent->Next();
            m_pPreviousEvent = m_pEvent->Prev();
            UpdateMessage();
        }
        return true;
    case 0x83:
        if (m_pFolderHudElement->m_pFolderList->GetSelectedItem())
        {
            PlayTransitionSound(0);
            eventSystem->RemoveEvent(m_pEvent);
        }
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}

void AMailReadingState::OnInsertion()
{
    AGameState::OnInsertion();
    g_oTheApp.GetRootTask()->GetGUISystem();
    AGUIGameHUD& hudState = m_oHUDState;
    hudState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5924B));
    hudState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 0x20));
    hudState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 0x4000));
    hudState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() & ~2));
    hudState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() & ~0x8000));
}

void AMailReadingState::OnDeactivate()
{
    PlayTransitionSound(6);
    g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->RequestFocus();
    m_pFolderHudElement->f5b20e0(false);
    m_pParkEventMessageWindow->SetVisible(false);
    m_oFolderChangeListener.Disconnect();
    m_oEventArrivalListener.Disconnect();
    m_oEventRemovalListener.Disconnect();
    m_oScrollListener.Disconnect();
    m_oGotoListener.Disconnect();
    m_oDeleteListener.Disconnect();
    AGameState::OnDeactivate();
}

AMailReadingState::~AMailReadingState()
{
    m_pParkEventMessageUrgency->SetParameter(0, Toshi::TLString());
    m_pParkEventMessageSourceTitle->SetParameter(0, Toshi::TLString());
    m_pParkEventMessageSourceName->SetParameter(0, Toshi::TLString());
    m_pParkEventMessageMailCount->SetParameter(0, Toshi::TLString());
    m_pParkEventMessageMessage->SetParameter(0, Toshi::TLString());
    m_pParkEventMessageWindow->InvalidateComponentCache(true);
}

void AMailReadingState::PlayMessageVoice()
{
    ASoundManager::VOICE voice;
    switch (m_pEvent->m_pInfo->m_iType)
    {
        case 0:
            voice = static_cast<ASoundManager::VOICE>(0);
            break;
        case 1:
            voice = static_cast<ASoundManager::VOICE>(1);
            break;
        case 2:
            voice = static_cast<ASoundManager::VOICE>(2);
            break;
        case 3:
            voice = static_cast<ASoundManager::VOICE>(5);
            break;
        case 4:
            voice = static_cast<ASoundManager::VOICE>(4);
            break;
        case 5:
            voice = static_cast<ASoundManager::VOICE>(6);
            break;
        case 6:
            voice = static_cast<ASoundManager::VOICE>(7);
            break;
        case 7:
            voice = static_cast<ASoundManager::VOICE>(3);
            break;
        default:
            voice = static_cast<ASoundManager::VOICE>(0);
            break;
    }
    AParkEvent::ActionType type;
    if (m_pEvent->CanDoAction(type) == true)
    {
        if (m_pEvent->m_pInfo->m_iPriority == 2)
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlayVoice(voice, static_cast<ASoundManager::VOICETYPE>(2));
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlayVoice(voice, static_cast<ASoundManager::VOICETYPE>(0));
        }
    }
}

bool __stdcall AMailReadingState::OnFolderChange(AMailReadingState* state, PGUIListBox* listBox, Toshi::PGUIItemChangeEvent* event)
{
    g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface();
    AMailFolderItemData* item = static_cast<AMailFolderItemData*>(event->m_pItem);
    state->m_pFolder = item ? item->m_pFolder : 0;
    if (state->m_pFolder)
    {
        state->m_pEvent = state->m_pFolder->m_oEvents.Begin();
        state->m_pPreviousEvent = state->m_pEvent->Prev();
        state->UpdateMessage();
        m_pParkEventMessageWindow->SetVisible(true);
    }
    else
    {
        state->m_pEvent = 0;
        state->m_pPreviousEvent = 0;
        m_pParkEventMessageWindow->SetVisible(false);
    }
    return true;
}

bool __stdcall AMailReadingState::OnParkEventRemoval(AMailReadingState* state, AParkEventSystem* system, AParkEvent* event)
{
    if (AParkEventSystem::GetParkEventSystem()->IsFolderSetEmpty() == true)
    {
        state->RemoveSelf();
        return true;
    }
    if (event == state->m_pEvent)
    {
        AParkEventSystem::Folder* folder = state->m_pFolder;
        if (state->m_pPreviousEvent && state->m_pPreviousEvent != folder->m_oEvents.End())
        {
            state->m_pEvent = state->m_pPreviousEvent;
        }
        else
        {
            state->m_pEvent = folder->m_oEvents.Begin();
        }
        state->m_pPreviousEvent = state->m_pEvent->Prev();
    }
    else if (event == state->m_pPreviousEvent)
    {
        state->m_pPreviousEvent = state->m_pEvent->Prev();
    }
    state->UpdateMessage();
    return true;
}

bool __stdcall AMailReadingState::OnScrollBar(AMailReadingState* state, PGUISliderBar* sliderBar, Toshi::TGUIValueChangeEvent* event)
{
    int index = event->m_oValue.GetInteger();
    Toshi::TNodeList<AParkEvent>::Iterator it = state->m_pFolder->m_oEvents.Begin();
    while (index-- > 0)
    {
        ++it;
    }
    state->m_pEvent = it.Get();
    state->m_pPreviousEvent = state->m_pEvent->Prev();
    state->UpdateMessage();
    return true;
}

AParkEvent* AMailReadingState::FindItem(AParkEventSystem::Folder* folder, int index)
{
    Toshi::TNodeList<AParkEvent>::Iterator it = folder->m_oEvents.Begin();
    while (it != folder->m_oEvents.End() && index > 0)
    {
        ++it;
        index--;
    }
    return it.Get();
}

// Shows the folder that is selected in the list; the window of the message stands above the list
void AMailReadingState::OnActivate()
{
    AGameState::OnActivate();
    PlayTransitionSound(6);
    g_oTheApp.GetRootTask()->GetGUISystem();
    PGUIListBox* folderList = m_pFolderHudElement->m_pFolderList;
    AParkEventSystem* eventSystem = AParkEventSystem::GetParkEventSystem();
    m_oFolderChangeListener.Connect(folderList->GetItemChangeEmitter(), this, OnFolderChange, 0);
    m_oEventArrivalListener.Connect(&eventSystem->m_oEventAddedEmitter, this, OnParkEventArrival, 0);
    m_oEventRemovalListener.Connect(&eventSystem->m_oEventRemovedEmitter, this, OnParkEventRemoval, 0);
    m_oScrollListener.Connect(&m_pParkEventMessageScrollBar->m_oValueChangeEmitter, this, OnScrollBar, 0);
    m_oGotoListener.Connect(&m_pParkEventMessageGoto->m_oActionEmitter, this, OnGotoButton, 0);
    m_oDeleteListener.Connect(&m_pParkEventMessageDelete->m_oActionEmitter, this, OnDeleteButton, 0);
    m_pFolderHudElement->vf16(true);
    m_pFolderHudElement->f5b20e0(true);
    folderList->RefreshItemList();
    folderList->SelectItem(folderList->GetItemData()->Head());
    folderList->RefreshItemList();
    int x;
    int y;
    m_pFolderHudElement->GetPosition(x, y);
    m_pParkEventMessageWindow->SetFixedWidth(Toshi::TMath::Min(400, m_pFolderHudElement->GetWidth()));
    m_pParkEventMessageWindow->SetFixedHeight(Toshi::TMath::Min(350, y - 8 - AGUISystem::SCREEN_MARGIN_TOP));
    m_pParkEventMessageWindow->SetPosition(x, y - m_pParkEventMessageWindow->GetHeight() - 8);
    m_pParkEventMessageWindow->Layout(-1, -1);
    m_pParkEventMessageWindow->Pack();
    AMailFolderItemData* item = static_cast<AMailFolderItemData*>(folderList->GetSelectedItem());
    m_pFolder = item ? item->m_pFolder : 0;
    m_pEvent = m_pFolder->m_oEvents.Tail();
    m_pPreviousEvent = m_pEvent->Prev();
    UpdateMessage();
}
