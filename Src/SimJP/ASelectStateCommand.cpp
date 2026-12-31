// ASelectState: the commands for the selected unit.
#include "ASelectState.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "ATacMapState.h"
#include "AUnit.h"
#include "AUnitOrder.h"
#include "AUnitOrders.h"
#include "AUnitOrdersState.h"
#include "AUnitSelection.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

bool ASelectState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (!m_pSelectedUnit.IsValid())
    {
        return false;
    }
    AUnit* unit = m_pSelectedUnit->GetUnit();
    if (unit == 0)
    {
        return false;
    }
    AUnitSelection* selection = AParkManager::GetUnitSelection();
    m_bUnk80 = true;
    switch (command)
    {
    case 0x2B:
        // the menu of orders, when the pointer is over the screen and not over a widget
        if (AGUISystem::GetGUISystem()->GetScreen()->GetWidgetUnderPointer() == AGUISystem::GetGUISystem()->GetScreen())
        {
            if (unit->GetOrders()->GetOrderList().IsEmpty())
            {
                return AGameState::ProcessCommand(command, widget);
            }
            TransferControl(new AUnitOrdersState(m_pSelectedUnit, static_cast<AUnitOrder::Type>(0x20)));
            return true;
        }
        break;
    case 4:
    case 5:
    case 6:
        m_bUnk80 = AGUISystem::GetGUISystem()->IsHUDVisible();
        break;
    case 0x30:
        {
            AGUISystem* gui = AGUISystem::GetGUISystem();
            gui->SetHUDVisible(!gui->IsHUDVisible());
            gui->UpdateHUDComponents();
            return true;
        }
    case 0x1B:
        selection->SetSelectedUnit(unit);
        selection->SelectNextUnitSameType();
        m_pSelectedUnit = selection->GetSelectedUnit()->m_oProxy;
        UpdateSelection();
        return true;
    case 0x1C:
        selection->SetSelectedUnit(unit);
        selection->SelectPrevUnitSameType();
        m_pSelectedUnit = selection->GetSelectedUnit()->m_oProxy;
        UpdateSelection();
        return true;
    case 0x2E:
        {
            const AUnitOrder* order = GetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(2));
            if (order != 0 && order->is_allowed(unit))
            {
                return order->execute(unit);
            }
            return false;
        }
    case 0x2F:
        {
            const AUnitOrder* order = GetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(3));
            if (order != 0 && order->is_allowed(unit))
            {
                return order->execute(unit);
            }
            return false;
        }
    case 0x2D:
        {
            const AUnitOrder* order = GetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(1));
            if (order != 0 && order->is_allowed(unit))
            {
                return order->execute(unit);
            }
            return false;
        }
    case 0x87:
        m_pSelectedUnit = 0;
        TransferControl(new ATacMapState);
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
