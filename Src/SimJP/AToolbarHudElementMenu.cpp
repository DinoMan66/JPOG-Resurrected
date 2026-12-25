// AToolbarHudElement: the menu bar with the park's menus and the orders of the selected unit.
#include "AToolbarHudElement.h"
#include "AApplication.h"
#include "AGameMenuState.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AStartMenuState.h"
#include "AUnit.h"
#include "AUnitOrders.h"
#include "PGUIButton.h"
#include "PGUIMenuBar.h"
#include "PGUIMenuTree.h"
#include "PPropertyValue.h"
#include "TGUIActionEvent.h"
#include "TGUIRolloverEvent.h"
#include "TGUIStyle.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void AToolbarHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    m_bShowBackButton = (components & 0x4000) != 0;
    m_bShowMenuBar = (components & 0x8000) != 0;
    SetEnabled(m_bShowBackButton || m_bShowMenuBar);
    m_pMenuBar->SetVisible(m_bShowMenuBar);
}

// The back button is only shown while the first context command is one that goes back.
void AToolbarHudElement::Imp_Update(float deltaTime)
{
    AGUIGameHUD& hud = ARootStateController::GetRootStateController()->GetCurrentHUDState();
    if (m_bShowBackButton && (hud.GetContextCommand(0) == 5 || hud.GetContextCommand(0) == 6 || hud.GetContextCommand(0) == 4))
    {
        m_pBackButton->SetVisible(m_bShowBackButton ? true : false);
    }
    else
    {
        m_pBackButton->SetVisible(false);
    }
}

void AToolbarHudElement::DoMenuCommand(AGUIMenuItem* item)
{
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    Toshi::TPCString command = item->GetCommand();
    if (m_pUnitMenu != 0)
    {
        AUnit* unit = m_oSelectedUnit->GetUnit();
        if (unit != 0 && !unit->IsDying())
        {
            const AUnitOrder* order = unit->GetOrders()->FindOrder(item->GetCommand(), 0);
            if (order->is_allowed(m_oSelectedUnit->GetUnit()))
            {
                order->execute(m_oSelectedUnit->GetUnit());
            }
        }
    }

    if (command == m_oStartMenuCommand)
    {
        state.TransferControl(new AStartMenuState);
    }
    else if (command == m_aoMenuCommands[0])
    {
        state.TransferControl(new AGameMenuState(m_aoMenus[0]));
    }
    else if (command == m_aoMenuCommands[1])
    {
        state.TransferControl(new AGameMenuState(m_aoMenus[1]));
    }
    else if (command == m_aoMenuCommands[2])
    {
        state.TransferControl(new AGameMenuState(m_aoMenus[2]));
    }
    else if (command == m_aoMenuCommands[3])
    {
        state.TransferControl(new AGameMenuState(m_aoMenus[3]));
    }
}

bool AToolbarHudElement::OnBackEvent(AToolbarHudElement* element, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.ProcessCommand(state.GetHUDState().GetContextCommand(0), button);
    return true;
}

// Shows the parameters of the button under the pointer in the hint, or clears the hint.
bool AToolbarHudElement::OnRolloverEvent(AToolbarHudElement* element, Toshi::TGUIScreen* screen, Toshi::TGUIRolloverEvent* event)
{
    Toshi::TGUIWidget* widget = event->m_pWidget;
    if (widget != 0 && widget->GetParentWidget() == element->m_pMenuBar)
    {
        for (int i = 0; i < element->m_pHint->GetStyle()->GetParameterCount(); i++)
        {
            element->m_pHint->SetParameter(i, widget->GetParameter(i));
        }
        element->m_pHint->Pack();
    }
    else
    {
        for (int i = 0; i < element->m_pHint->GetStyle()->GetParameterCount(); i++)
        {
            element->m_pHint->SetParameter(i, PPropertyValue());
        }
    }
    return true;
}

bool AToolbarHudElement::update_menu_item(PGUIMenuTreeItem* item, void* element)
{
    AGUIMenuItem* menuItem = static_cast<AGUIMenuItem*>(item);
    AUnit* unit = AUnit::GetUnitFromProxy(static_cast<AToolbarHudElement*>(element)->m_oSelectedUnit);
    const AUnitOrder* order = unit->GetOrders()->FindOrder(menuItem->GetCommand(), 0);
    if (order != 0)
    {
        if (order->is_allowed(unit))
        {
            menuItem->AddState(AGUIMenuItem::STATE_ENABLED);
        }
        else
        {
            menuItem->RemoveState(AGUIMenuItem::STATE_ENABLED);
        }
    }
    return true;
}
