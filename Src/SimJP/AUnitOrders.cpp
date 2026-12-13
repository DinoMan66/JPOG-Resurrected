// AUnitOrders: the order and command menus of a unit.
#include "AUnitOrders.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitOrders)

AGUIMenuItem* AUnitOrders::GetOrderMenu()
{
    return m_pOrderMenu;
}

AGUIMenuItem* AUnitOrders::GetCommandMenu()
{
    return m_pCommandMenu;
}
