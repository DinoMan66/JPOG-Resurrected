// AUnitOrdersState: the menu with the orders of a unit.
#include "AUnitOrdersState.h"
#include "AUnitOrders.h"
#include "AUnitOrder.h"
#include "AUnit.h"
#include "AGUIMenuItem.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AGUISystem.h"
#include "TNewDelete.h"

AUnitOrdersState::AUnitOrdersState(Toshi::TManagedPtr<AUnitProxy> unit, AUnitOrder::Type type)
    : AMenuState(0, 0), m_pUnit(unit)
{
    if (type & 0x10)
    {
        m_pMenuItem = unit->GetUnit()->GetOrders()->GetOrderMenu();
    }
    else if (type & 0x20)
    {
        m_pMenuItem = unit->GetUnit()->GetOrders()->GetCommandMenu();
    }
    m_pMenu = AGUISystem::GetGUISystem()->GetMenu();
    static_cast<PGUIMenuTreeItem*>(m_pMenu->GetRootItem())->AddItem(static_cast<PGUIMenuTreeItem*>(m_pMenuItem));
}

AUnitOrdersState::~AUnitOrdersState()
{
    m_pMenu->GetRootItem()->RemoveItem(m_pMenuItem);
}

void AUnitOrdersState::DoMenuCommand(AGUIMenuItem* item)
{
    if (m_pUnit->GetUnit())
    {
        const AUnitOrder* order = m_pUnit->GetUnit()->GetOrders()->FindOrder(item->GetCommand(), 0);
        AUnit* unit = m_pUnit->GetUnit();
        RemoveSelf();
        if (order->is_allowed(unit))
        {
            order->execute(unit);
        }
    }
}

bool __stdcall AUnitOrdersState::update_menu_item(PGUIMenuTreeItem* item, void* state)
{
    AUnitOrdersState* ordersState = static_cast<AUnitOrdersState*>(state);
    const AUnitOrder* order = ordersState->m_pUnit->GetUnit()->GetOrders()->FindOrder(static_cast<AGUIMenuItem*>(item)->GetCommand(), 0);
    if (order)
    {
        if (order->is_allowed(ordersState->m_pUnit->GetUnit()))
        {
            item->AddState(1);
        }
        else
        {
            item->RemoveState(1);
        }
    }
    return true;
}

void AUnitOrdersState::UpdateMenu()
{
    m_pMenuItem->RecurseTree(0, 0, update_menu_item, this);
}

void AUnitOrdersState::FlushUnitProxy()
{
    m_pUnit = 0;
}

void AUnitOrdersState::OnDeactivate()
{
    ACameraManager::GetCameraManager()->GetActiveCamera()->SetProjectionCentre(0.5f, 0.5f, true);
    AMenuState::OnDeactivate();
}
