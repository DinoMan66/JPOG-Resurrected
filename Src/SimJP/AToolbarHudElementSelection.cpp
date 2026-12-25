// AToolbarHudElement: the selected unit, whose orders replace the park's menus in the menu bar.
#include "AToolbarHudElement.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "AUnit.h"
#include "AUnitOrders.h"
#include "PGUIMenuBar.h"

void AToolbarHudElement::SetSelectedUnit(Toshi::TManagedPtr<AUnitProxy> unit)
{
    m_oSelectedUnit = unit;
    AGUISystem::GetGUISystem();
    if (m_pUnitMenu != 0)
    {
        m_pMenu->GetRootItem()->RemoveItem(m_pUnitMenu);
        m_pUnitMenu = 0;
    }
    AUnit* selectedUnit = AUnit::GetUnitFromProxy(m_oSelectedUnit);
    if (selectedUnit != 0)
    {
        m_pUnitMenu = selectedUnit->GetOrders()->GetCommandMenu();
        m_pMenu->GetRootItem()->PGUIMenuTreeItem::AddItem(m_pUnitMenu);
        m_pMenuBar->SetRootItem(m_pUnitMenu);
        UpdateMenu();
    }
    else
    {
        m_oSelectedUnit = 0;
        m_pMenuBar->SetRootItem(m_pMenu->FindItemByCommand(m_oOrdersCommand, true));
    }
}
