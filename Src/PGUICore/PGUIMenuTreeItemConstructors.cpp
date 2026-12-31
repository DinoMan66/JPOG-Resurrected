// PGUIMenuTreeItem: the constructors. The base class's constructor is inlined here, the factory's is called.
#define PGUICORE_EXPORTS
#define PGUIPROPERTYVALUEFACTORY_CTOR_NOT_INLINED
#define PGUIITEMDATA_CTOR_INLINED
#include "PGUIItemData.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"

inline int PGUIMenuTreeItemStyle::GetParameterCount() const
{
    return m_pCurrentItemStyle->GetParameterCount();
}

PGUIMenuTreeItem::PGUIMenuTreeItem(PGUIMenuTreeItemStyle* style, int parameterCount, unsigned int state)
    : PGUIItemData(parameterCount, state), m_pStyle(style), m_pParent(0)
{
}

PGUIMenuTreeItem::PGUIMenuTreeItem(PGUIMenuTreeItemStyle* style, const Toshi::TLString& label)
    : PGUIItemData(style == 0 ? 0 : style->GetParameterCount(), 4), m_pStyle(style), m_pParent(0)
{
    if (style != 0) {
        m_pParameterValues[0] = label;
    }
}

// The copy gets its own values and copies of all the items below it
PGUIMenuTreeItem::PGUIMenuTreeItem(const PGUIMenuTreeItem& other) : PGUIItemData(0, 5), m_pStyle(other.m_pStyle), m_pParent(0)
{
    if (m_pStyle != 0) {
        m_pParameterValues = new PPropertyValue[m_pStyle->GetParameterCount()];
    }
    for (int i = 0; i < m_pStyle->GetParameterCount(); i++) {
        m_pParameterValues[i] = other.m_pParameterValues[i];
    }
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = other.m_oChildren.Begin(); it != other.m_oChildren.End(); ++it) {
        PGUIMenuTreeItem* child = static_cast<PGUIMenuTreeItem*>(it->Clone());
        child->m_pParent = this;
        m_oChildren.InsertTail(child);
    }
}
