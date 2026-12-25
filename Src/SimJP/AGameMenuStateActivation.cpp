// AGameMenuState: constructors, the preview of the selected building and the question about the emergency mode.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGameMenuState.h"
#include "AApplication.h"
#include "ABuildPreviewPopup.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "PGUIDialog.h"
#include "TGUIWidget.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AGameMenuState::AGameMenuState() : AMenuState(static_cast<AGUISystem::Menu>(0)), m_unkB0(0.0f)
{
    m_pBuildPreviewPopup = static_cast<ABuildPreviewPopup*>(g_oTheApp.GetRootTask()->GetGUISystem()->GetCachedGameDialog(&ABuildPreviewPopup::m_sClass));
}

AGameMenuState::AGameMenuState(const Toshi::TPCString& menu) : AMenuState(menu)
{
    m_pBuildPreviewPopup = static_cast<ABuildPreviewPopup*>(g_oTheApp.GetRootTask()->GetGUISystem()->GetCachedGameDialog(&ABuildPreviewPopup::m_sClass));
}

void AGameMenuState::OnActivate()
{
    AMenuState::OnActivate();
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    guiSystem->GetMenu();
    guiSystem->AddDialog(m_pBuildPreviewPopup->GetGUIDialog());
    m_pBuildPreviewPopup->GetGUIDialog()->SetVisible(false);
}

void AGameMenuState::OnDeactivate()
{
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::TLString noHint;
    m_oHUDState.SetHintMessage(noHint, 0.0f);
    guiSystem->RemoveDialog(m_pBuildPreviewPopup->GetGUIDialog());
    AMenuState::OnDeactivate();
}

// While the preview shows, a building can only be chosen when it is available.
bool AGameMenuState::DoMenuPreCommand(AGUIMenuItem* item)
{
    if (!m_pBuildPreviewPopup->GetGUIDialog()->IsVisible() || m_unk98 == true)
    {
        return true;
    }
    return false;
}

bool AGameMenuState::OnEmergencyModeResponse(AGameMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        AParkManager::GetParkManager()->ToggleParkEmergencyMode();
    }
    state->RemoveSelf();
    return false;
}

// Asks first; when the mode cannot be changed now, the popup only says why.
bool AGameMenuState::ToggleEmergencyMode()
{
    Toshi::TLString heading;
    Toshi::TLString message;
    Toshi::TLString hint;
    AGUICommands::eSimJPCommandEnum command1;
    AGUICommands::eSimJPCommandEnum command2;
    bool pauseGame;
    if (AParkManager::GetParkManager()->GetToggleParkEmergencyInfo(heading, message, hint))
    {
        command1 = static_cast<AGUICommands::eSimJPCommandEnum>(0x12);
        command2 = static_cast<AGUICommands::eSimJPCommandEnum>(0x13);
        pauseGame = false;
    }
    else
    {
        command1 = static_cast<AGUICommands::eSimJPCommandEnum>(0);
        command2 = static_cast<AGUICommands::eSimJPCommandEnum>(5);
        pauseGame = true;
    }
    AMessagePopupState* popup = new AMessagePopupState(heading, message, pauseGame, command1, command2,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    if (!pauseGame)
    {
        m_oEmergencyModeListener.Connect(&popup->m_oResponseEmitter, this, OnEmergencyModeResponse, 0);
    }
    TransferControl(popup);
    return true;
}
