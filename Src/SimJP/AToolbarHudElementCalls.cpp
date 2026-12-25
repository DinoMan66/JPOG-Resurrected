// AToolbarHudElement: the event handlers, which call the functions of AToolbarHudElementMenu.cpp out of line.
#include "AToolbarHudElement.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "AUnit.h"
#include "AUnitOrders.h"
#include "PGUIMenuBar.h"
#include "PGUIMenuTree.h"
#include "TGUIActionEvent.h"

bool AToolbarHudElement::OnActionEvent(AToolbarHudElement* element, PGUIMenuTree* menu, Toshi::TGUIActionEvent* event)
{
    if (!element->m_bShowMenuBar)
    {
        return true;
    }
    if (event->m_unk0 == 0)
    {
        AGUIMenuItem* item = static_cast<AGUIMenu*>(menu)->GetSelectedMenuItem();
        if (menu->IsInvoked())
        {
            menu->CancelMenu();
        }
        element->DoMenuCommand(item);
    }
    else if (event->m_unk0 == 1)
    {
        if (menu->IsInvoked())
        {
            menu->CancelMenu();
        }
    }
    return true;
}

void AToolbarHudElement::UpdateMenu()
{
    if (AUnit::GetUnitFromProxy(m_oSelectedUnit) != 0 && m_pUnitMenu != 0)
    {
        m_pUnitMenu->RecurseTree(0, 0, update_menu_item, this);
        m_pMenuBar->UpdateMenu();
    }
}
