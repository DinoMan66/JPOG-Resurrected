// AUnitOrders (SimJP.exe): the order and command menus of a unit.
#ifndef AUNITORDERS_H
#define AUNITORDERS_H
#include "AUnitOrder.h"
#include "TNodeList.h"

class AGUIMenuItem;

class AUnitOrders
{
public:
    AUNITORDERS_API AUnitOrders();
    AUNITORDERS_API AUnitOrders(const AUnitOrders& other);
    AUNITORDER_API ~AUnitOrders()
    {
    }
    AUNITORDERS_API void AddOrder(AUnitOrder::Type type, const Toshi::TPCString& name, const Toshi::TLString& label, const Toshi::TLString& hint,
                  AUnitOrder::Hack& hack);
    // The next order of that type or name after 'previous' (from the first one when it is 0)
    AUNITORDERS_API const AUnitOrder* FindOrder(AUnitOrder::Type type, const AUnitOrder* previous) const;
    AUNITORDERS_API const AUnitOrder* FindOrder(const Toshi::TPCString& name, const AUnitOrder* previous) const;
    // In-class inline: the original never calls it out of line.
    AUNITORDER_API AGUIMenuItem* GetOrderMenu()
    {
        return m_pOrderMenu;
    }
    // In-class inline: the original never calls it out of line.
    AUNITORDER_API AGUIMenuItem* GetCommandMenu()
    {
        return m_pCommandMenu;
    }
    Toshi::TNodeList<AUnitOrder>& GetOrderList()
    {
        return m_oOrders;
    }

private:
    /* 0x00 */ Toshi::TNodeList<AUnitOrder> m_oOrders;
    /* 0x10 */ AGUIMenuItem* m_pCommandMenu;
    /* 0x14 */ AGUIMenuItem* m_pOrderMenu;
};

// original macro: 26 calls in the six InsertOrders functions pair the string "Order_X" with IsOrderAllowed_X and ExecuteOrder_X.
// 'textID' is the order's label, the text after it its hint.
#define ADD_UNIT_ORDER(UnitClass, Order, type, textID)                                                       \
    {                                                                                                        \
        AUnitOrder::Hack hack = {                                                                            \
            static_cast<AUnitOrder::Function>(&UnitClass::IsOrderAllowed_##Order),                           \
            static_cast<AUnitOrder::Function>(&UnitClass::ExecuteOrder_##Order)                              \
        };                                                                                                   \
        ms_poUnitOrders->AddOrder(static_cast<AUnitOrder::Type>(type),                                       \
                                  Toshi::TSystem::GetCStringPool()->Get("Order_" #Order),                    \
                                  Toshi::TSystem::GetLocale()->Get(textID),                                  \
                                  Toshi::TSystem::GetLocale()->Get(textID + 1), hack);                       \
    }

#endif
