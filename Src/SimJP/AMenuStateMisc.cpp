// AMenuState: a menu item asks before it is selected.
#include "AMenuState.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "PGUIItemChangeEvent.h"
#include "AGUIMenuItem.h"
#include "TGUIActionEvent.h"

extern AApplication g_oTheApp;

bool AMenuState::OnPreSelectEvent(AMenuState* state, PGUIMenuTree*, PGUIMenuTree::PreSelectionEvent* event)
{
    if (state->m_bMenuActive == true)
    {
        event->m_bAllowed = state->DoMenuPreCommand(static_cast<AGUIMenuItem*>(event->m_pItem));
    }
    return false;
}

// Action 0 runs the selected item, action 1 closes the menu
bool AMenuState::OnActionEvent(AMenuState* state, PGUIMenuTree* menuTree, Toshi::TGUIActionEvent* event)
{
    if (state->m_bMenuActive == true)
    {
        if (event->m_unk0 == 0)
        {
            state->DoMenuCommand(static_cast<AGUIMenuItem*>(menuTree->GetSelectedItem()));
        }
        else if (event->m_unk0 == 1)
        {
            state->RemoveSelf();
        }
    }
    return true;
}

bool AMenuState::OnItemChangeEvent(AMenuState* state, PGUIMenuTree* menuTree, Toshi::PGUIItemChangeEvent* event)
{
    AGUIMenuItem* item = static_cast<AGUIMenuItem*>(event->m_pItem);
    g_oTheApp.GetRootTask()->GetGUISystem();
    if (item)
    {
        state->GetHUDState().SetHintMessage(item->GetHint(), 0.0f);
    }
    else
    {
        state->GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    }
    state->m_pCurrentItem = item;
    state->DoMenuChange(item);
    state->UpdateContextButtons();
    return true;
}

void AMenuState::UpdateContextButtons()
{
    g_oTheApp.GetRootTask()->GetGUISystem();
    if (m_pCurrentItem == 0 || (m_pCurrentItem->GetState() & 1) == 0)
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(2), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
    else if (m_pCurrentItem->GetChildren().IsEmpty())
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(2), static_cast<AGUICommands::eSimJPCommandEnum>(3));
    }
    else
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(2), static_cast<AGUICommands::eSimJPCommandEnum>(0xB));
    }
}
