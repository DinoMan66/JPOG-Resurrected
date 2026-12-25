// AMenuState: a game state that shows a menu.
#include "AMenuState.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGUISystem.h"
#include "PGUIMenuTree.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(AMenuState)

bool AMenuState::DoMenuPreCommand(AGUIMenuItem* menuItem)
{
    return true;
}

bool AMenuState::ParentAllowed(ARootState& parent)
{
    return true;
}

void AMenuState::SetMenu(AGUIMenu* menu, AGUIMenuItem* item)
{
    m_pMenu = menu;
    m_pMenuItem = item;
}

void AMenuState::OnRemoval()
{
    ARootState::OnRemoval();
}

void AMenuState::OnInsertion()
{
    ARootState::OnInsertion();
    g_oTheApp.GetRootTask()->GetGUISystem();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4A));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    PlayTransitionSound(6);
}

void AMenuState::OnDeactivate()
{
    if (m_bMenuActive)
    {
        m_pCurrentItem = g_oTheApp.GetRootTask()->GetGUISystem()->DeactivateMenu();
    }
    m_oPreSelectListener.Disconnect();
    m_oActionListener.Disconnect();
    m_oItemChangeListener.Disconnect();
    m_bMenuActive = false;
    ARootState::OnDeactivate();
}

bool AMenuState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    // commands 4, 5 and 6 belong to the menu, so the base state never sees them
    if (command == 4 || command == 5 || command == 6)
    {
        return false;
    }
    return ARootState::ProcessCommand(command, widget);
}

void AMenuState::PositionInfoPanel(Toshi::TGUIWidget* panel)
{
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    guiSystem->GetMenu()->GetCurrentMenu();
    guiSystem->GetMenu()->GetCurrentMenu();
    int centre = guiSystem->m_pScreen->GetWidth() / 2;
    panel->SetPosition(centre + 0x10, AGUISystem::SCREEN_MARGIN_TOP);
    int width = guiSystem->m_pScreen->GetWidth();
    int height = guiSystem->m_pScreen->GetHeight();
    panel->SetFixedSize(width - (AGUISystem::SCREEN_MARGIN_RIGHT + centre + 0x10), height - AGUISystem::SCREEN_MARGIN_TOP - guiSystem->GetMenu()->m_iMarginBottom);
}
