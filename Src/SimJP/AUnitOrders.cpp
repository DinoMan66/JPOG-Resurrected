// AUnitOrders: the order and command menus of a unit.
#include "AUnitOrders.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TNewDelete.h"
#include "TSystem.h"

AUnitOrders::AUnitOrders()
{
    m_pCommandMenu = 0;
    m_pOrderMenu = 0;
    PGUIMenuTreeItemStyle* style = AGUISystem::GetGUISystem()->GetDiscMenuStyle();
    m_pCommandMenu = new AGUIMenuItem(style, 5);
    m_pOrderMenu = 0;
}

AUnitOrders::AUnitOrders(const AUnitOrders& other)
{
    m_pCommandMenu = other.m_pCommandMenu == 0 ? 0 : other.m_pCommandMenu->Clone();
    m_pOrderMenu = other.m_pOrderMenu == 0 ? 0 : other.m_pOrderMenu->Clone();
    for (Toshi::TNodeList<AUnitOrder>::Iterator it = other.m_oOrders.Begin(); it != other.m_oOrders.End(); ++it)
    {
        m_oOrders.InsertTail(new AUnitOrder(*it.Get()));
    }
}

void AUnitOrders::AddOrder(AUnitOrder::Type type, const Toshi::TPCString& name, const Toshi::TLString& label, const Toshi::TLString& hint,
                           AUnitOrder::Hack& hack)
{
    Toshi::TGUITextureSection* icon = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(name);
    m_oOrders.InsertTail(new AUnitOrder(type, name, label, hack));

    Toshi::TLString hints[2];
    for (int i = 0; i < 2; i++)
    {
        hints[i] = hint;
    }
    AGUIMenuItem* item = new AGUIMenuItem(m_pCommandMenu->GetStyle(), name, hints, label, icon, static_cast<AGUIMenuItem::ItemType>(2), 5);
    switch (type)
    {
    case 0x10:
        m_pOrderMenu->PGUIMenuTreeItem::AddItem(item);
        break;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        // The item that opens the orders is also the root of their menu
        if (m_pOrderMenu == 0 && name == Toshi::TSystem::GetCStringPool()->Get("Order_Orders"))
        {
            m_pOrderMenu = item->Clone();
        }
        m_pCommandMenu->PGUIMenuTreeItem::AddItem(item);
        break;
    }
}

const AUnitOrder* AUnitOrders::FindOrder(AUnitOrder::Type type, const AUnitOrder* previous) const
{
    Toshi::TNodeList<AUnitOrder>::Iterator it = m_oOrders.Begin();
    if (previous)
    {
        it = const_cast<AUnitOrder*>(previous);
        ++it;
    }
    for (; it != m_oOrders.End(); ++it)
    {
        if (type == it->GetType())
        {
            return it.Get();
        }
    }
    return 0;
}

const AUnitOrder* AUnitOrders::FindOrder(const Toshi::TPCString& name, const AUnitOrder* previous) const
{
    Toshi::TNodeList<AUnitOrder>::Iterator it = m_oOrders.Begin();
    if (previous)
    {
        it = const_cast<AUnitOrder*>(previous);
        ++it;
    }
    for (; it != m_oOrders.End(); ++it)
    {
        if (name == it->m_oName)
        {
            return it.Get();
        }
    }
    return 0;
}
