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

// The menu opens in a corner of the screen or at the pointer
void AMenuState::OnActivate()
{
    ARootState::OnActivate();
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    AGUIMenu* menu = guiSystem->GetMenu();
    int x;
    int y;
    switch (GetMenuPosition())
    {
    case 0:
        x = AGUISystem::DIALOG_MARGIN_LEFT;
        y = AGUISystem::DIALOG_MARGIN_TOP;
        break;
    case 1:
        x = guiSystem->GetScreen()->GetWidth() - AGUISystem::DIALOG_MARGIN_RIGHT;
        y = AGUISystem::DIALOG_MARGIN_TOP;
        break;
    case MENUPOSITION_2:
        x = AGUISystem::DIALOG_MARGIN_LEFT;
        y = guiSystem->GetScreen()->GetHeight() - AGUISystem::DIALOG_MARGIN_BOTTOM;
        break;
    case 3:
        guiSystem->GetScreen()->GetPointerPosition(x, y);
        break;
    }
    m_oPreSelectListener.Connect(&menu->m_unk70, this, OnPreSelectEvent, 0);
    m_oActionListener.Connect(&menu->m_unk7C, this, OnActionEvent, 0);
    m_oItemChangeListener.Connect(&menu->m_unk88, this, OnItemChangeEvent, 0);
    AGUIMenuItem* currentItem = m_pCurrentItem;
    m_bMenuActive = guiSystem->ActivateMenu(m_pMenuItem, x, y);
    if (m_bMenuActive)
    {
        if (currentItem && (currentItem->GetState() & 5) == 5)
        {
            menu->SetSelectedItem(currentItem);
        }
        UpdateContextButtons();
    }
}
