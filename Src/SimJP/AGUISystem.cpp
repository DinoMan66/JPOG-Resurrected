// AGUISystem: the game's user interface - menus, dialogs, HUD and hints.
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "AGameDialog.h"
#include "AHudElement.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AFeatureInfo.h"
#include "TSystem.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGUISystem)

Toshi::TManagedPtr<Toshi::TGUIInterface> AGUISystem::GetTGUIInterface() const
{
    return m_pInterface;
}

PGUITRFontFactory* AGUISystem::GetFontFactory() const
{
    return m_pFontFactory;
}

Toshi::TGUIWidget* AGUISystem::GetContextMenu()
{
    return m_pContextMenu;
}

PGUIMenuTreeItemStyle* AGUISystem::GetListMenuStyle()
{
    return m_pListMenuStyle;
}

PGUIMenuTreeItemStyle* AGUISystem::GetDiscMenuStyleNoIcon()
{
    return m_pDiscMenuStyleNoIcon;
}

void AGUISystem::SetDialogMarginBottom(int margin)
{
    DIALOG_MARGIN_BOTTOM = margin;
}

void AGUISystem::SetDialogMarginTop(int margin)
{
    DIALOG_MARGIN_TOP = margin;
}

void AGUISystem::SetDialogMarginRight(int margin)
{
    DIALOG_MARGIN_RIGHT = margin;
}

void AGUISystem::SetDialogMarginLeft(int margin)
{
    DIALOG_MARGIN_LEFT = margin;
}

Toshi::TScene* AGUISystem::GetScene(int index)
{
    return m_apScenes[index];
}

Toshi::TSpriteShader* AGUISystem::GetShader()
{
    return m_pShader;
}

void AGUISystem::OnDeactivate()
{
}

bool AGUISystem::IsHUDVisible() const
{
    if (m_bHUDVisible && (m_iHUDState == 1 || m_iHUDState == 0))
    {
        return true;
    }
    return false;
}

void AGUISystem::RefreshHints()
{
    m_pMenu->RefreshHints();
}

AGUISystem* __stdcall AGUISystem::GetGUISystem()
{
    return g_oApplication.GetRootTask()->GetGUISystem();
}

AGUIMenuItem* AGUISystem::FindMenu(Menu menu)
{
    return m_pMenu->FindItemByCommand(m_aMenuCommands[menu], false);
}

AGUIMenuItem* AGUISystem::GetMenu(Menu menu)
{
    return m_pMenu->FindItemByCommand(m_aMenuCommands[menu], false);
}

AGUIMenu* AGUISystem::GetMenu()
{
    return m_pMenu;
}

void AGUISystem::LockHintMessage(const Toshi::TLString& message)
{
    m_bHintLocked = true;
    UpdateHintMessageText(message);
}

void AGUISystem::UpdateContextButtonLabels()
{
    m_pInputContext->UpdateStatusDisplay();
}

Toshi::TGUIWidget* AGUISystem::GetHUDDialog(AGUIGameHUD::HUDComponents component)
{
    switch (component)
    {
    case 8:
        return m_pHUDDialog;
    case 0x80:
        return m_pRadarDialog;
    }
    return 0;
}

Toshi::TManagedPtr<Toshi::TGUIInterface> AGUISystem::GetGUIInterface() const
{
    return m_pInterface;
}

bool __stdcall AGUISystem::OnFocusChange(AGUISystem* system, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    return true;
}

void AGUISystem::UpdateHintMessage()
{
    if (!m_pStatusPanel)
    {
        return;
    }
    AGUIGameHUD& hud = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState();
    if (!m_bHintLocked)
    {
        UpdateHintMessageText(hud.m_oHintMessage);
    }
    if (hud.m_oStatusMessage.GetLocalisedString().IsEmpty())
    {
        m_pStatusPanel->SetVisible(false);
    }
    else
    {
        m_pStatusLabel->SetParameter(0, hud.m_oStatusMessage);
        m_pStatusPanel->Layout(-1, -1);
        m_pStatusPanel->Pack();
        m_pStatusPanel->SetXPos((m_pScreen->GetWidth() - m_pStatusPanel->GetWidth()) / 2);
        m_pStatusPanel->SetVisible(true);
    }
}

void AGUISystem::OnActivate()
{
    m_oFeatureListener.Connect(g_oTheApp.GetRootTask()->GetFeatureInfo()->GetFeatureChangeEmitter(), this, OnFeatureChange, 0);
}

void AGUISystem::SetFeatureNAMessage(const Toshi::TWString& message)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (m_pRadarDialog)
    {
        Toshi::TWString text;
        text = L"This Feature Is Not Available [";
        text.Concat(message, -1);
        text.Concat(L"]", -1);
        m_pFeatureMessage->SetParameter(0, locale->GetTemporary(text));
        m_pRadarDialog->Layout(-1, -1);
        m_pRadarDialog->Pack();
        m_pRadarDialog->SetPositionCenter();
    }
}

bool AGUISystem::OnErrorEvent(AGUISystem* guiSystem, Toshi::TGUIInterface* guiInterface, Toshi::TGUIInterface::RuntimeError* error)
{
    Toshi::TWString().Format(L"TGUIInterface Message:\t%s\n", error->m_oSecond.GetString(0));
    return true;
}

bool AGUISystem::OnFeatureChange(AGUISystem* system, AFeatureInfo* featureInfo, AFeatureInfo::FeatureChangeEvent* event)
{
    AGUIMenuItem* rootItem = static_cast<AGUIMenuItem*>(system->GetMenu()->GetRootItem());
    if (rootItem)
    {
        AGUIMenuItem* item = rootItem->FindChildItem(event->m_oName, true);
        if (item)
        {
            if (event->m_uiFlags & 3)
            {
                item->RemoveState(1);
            }
            else
            {
                item->AddState(1);
            }
            system->m_pMenu->PropagateState(1, rootItem);
            if (system->GetMenu()->IsInvoked())
            {
                system->GetMenu()->UpdateMenu(0);
            }
        }
    }
    return true;
}
