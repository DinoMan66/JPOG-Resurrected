// PGUIItemData, PGUIMenuTreeItem and PGUIMenuTreeItemStyle accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "PGUIItemData.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"
#include "TGUIWidget.h"

PGUIItemData::PGUIItemData(int parameterCount, unsigned int state)
{
    m_pParameterValues = PGUIPropertyValueFactory::GetSingleton()->AllocateValueArray(parameterCount);
    m_uState = state;
}

// An item with a single parameter value
PGUIItemData::PGUIItemData(const PPropertyValue& value, unsigned int state)
{
    m_pParameterValues = new PPropertyValue[1];
    m_uState = state;
    m_pParameterValues[0] = value;
}

// The copy shares the parameter values of the original
PGUIItemData* PGUIItemData::Clone() const
{
    return new (tmalloc(sizeof(PGUIItemData), 0, -1)) PGUIItemData(*this);
}

PGUIItemData::~PGUIItemData()
{
    if (m_pParameterValues != 0) {
        PGUIPropertyValueFactory::GetSingleton()->DeallocateValueArray(m_pParameterValues);
    }
}

// An item can be selected when bit 0 and bit 2 of its state are both set
bool PGUIItemData::CanSelect() const
{
    return (m_uState & 5) == 5;
}

void PGUIItemData::SetState(unsigned int mask, bool set)
{
    if (set) {
        m_uState |= mask;
    } else {
        m_uState &= ~mask;
    }
}

PPropertyValue* PGUIItemData::GetParameterValues()
{
    return m_pParameterValues;
}

// Copies the item's parameter values into the widget (as many as its style takes) and its state bits 0, 2 and 4
void PGUIItemData::UpdateWidget(Toshi::TGUIWidget* widget)
{
    Toshi::TGUIStyle* style = widget->GetStyle();
    if (style != 0) {
        for (int i = 0; i < style->GetParameterCount(); i++) {
            widget->SetParameter(i, m_pParameterValues[i]);
        }
    }
    widget->SetState(0x15, m_uState);
}

PGUIMenuTreeItem* PGUIMenuTreeItem::Clone() const
{
    return new (tmalloc(sizeof(PGUIMenuTreeItem), 0, -1)) PGUIMenuTreeItem(*this);
}

PGUIMenuTreeItemStyle* PGUIMenuTreeItem::GetStyle() const
{
    return m_pStyle;
}

void PGUIMenuTreeItem::SetStyle(PGUIMenuTreeItemStyle* style)
{
    m_pStyle = style;
}

void PGUIMenuTreeItem::SetParent(PGUIMenuTreeItem* parent)
{
    m_pParent = parent;
}

Toshi::TGUIWidget* PGUIMenuTreeItemStyle::GetNextMenuTemplate() const
{
    return m_pNextMenuTemplate;
}

Toshi::TGUIWidget* PGUIMenuTreeItemStyle::GetCurrentMenuTemplate() const
{
    return m_pCurrentMenuTemplate;
}

Toshi::TGUIWidget* PGUIMenuTreeItemStyle::GetPreviousMenuTemplate() const
{
    return m_pPreviousMenuTemplate;
}

Toshi::TGUIStyle* PGUIMenuTreeItemStyle::GetNextItemStyle() const
{
    return m_pNextItemStyle;
}

Toshi::TGUIStyle* PGUIMenuTreeItemStyle::GetCurrentItemSelectedStyle() const
{
    return m_pCurrentItemSelectedStyle;
}

Toshi::TGUIStyle* PGUIMenuTreeItemStyle::GetCurrentItemStyle() const
{
    return m_pCurrentItemStyle;
}

int PGUIMenuTreeItemStyle::GetParameterCount() const
{
    return m_pCurrentItemStyle->GetParameterCount();
}

bool PGUIMenuTreeItem::IsParentOf(PGUIMenuTreeItem* item) const
{
    // walks up from the item through its ancestors
    for (PGUIMenuTreeItem* ancestor = item->m_pParent; ancestor != 0; ancestor = ancestor->m_pParent)
    {
        if (ancestor == this)
        {
            return true;
        }
    }

    return false;
}

PGUIMenuTreeItemStyle::PGUIMenuTreeItemStyle(Toshi::TGUIStyle* currentItemStyle, Toshi::TGUIStyle* currentItemSelectedStyle, Toshi::TGUIStyle* nextItemStyle,
    Toshi::TGUIWidget* previousMenuTemplate, Toshi::TGUIWidget* currentMenuTemplate, Toshi::TGUIWidget* nextMenuTemplate)
{
    m_pCurrentItemStyle = currentItemStyle;
    m_pCurrentItemSelectedStyle = currentItemSelectedStyle;
    m_pNextItemStyle = nextItemStyle;
    m_pPreviousMenuTemplate = previousMenuTemplate;
    m_pCurrentMenuTemplate = currentMenuTemplate;
    m_pNextMenuTemplate = nextMenuTemplate;
}

PGUIMenuTreeItemStyle::~PGUIMenuTreeItemStyle()
{
}

Toshi::TGUIStyle* PGUIMenuTreeItemStyle::GetItemStyle(DisplayLevel level) const
{
    switch (level) {
    case 0:
    case 1:
        return m_pCurrentItemStyle;
    case 2:
        return m_pNextItemStyle;
    }
    return 0;
}

Toshi::TGUIStyle* PGUIMenuTreeItemStyle::GetSelectedItemStyle(DisplayLevel level) const
{
    if (level != 0 && level != 1) {
        return 0;
    }
    return m_pCurrentItemSelectedStyle;
}

void PGUIMenuTreeItem::AddItem(PGUIMenuTreeItem* item)
{
    item->m_pParent = this;
    m_oChildren.InsertTail(item);
}

void PGUIMenuTreeItem::RemoveItem(PGUIMenuTreeItem* item)
{
    item->m_pParent = 0;
    m_oChildren.Remove(item);
}

void PGUIMenuTreeItem::DeleteItem(PGUIMenuTreeItem* item)
{
    item->m_pParent = 0;
    m_oChildren.Remove(item);
    delete item;
}

PGUIMenuTreeItem* PGUIMenuTreeItem::ChooseChildItem()
{
    if (m_oChildren.IsEmpty()) {
        return 0;
    }
    PGUIMenuTreeItem* item = static_cast<PGUIMenuTreeItem*>(m_oChildren.Head());
    if ((item->GetState() & 5) == 5) {
        return item;
    }
    return item->ChooseNextItem(1);
}

PGUIMenuTreeItem* PGUIMenuTreeItem::FindChildItem(int index)
{
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_oChildren.Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_oChildren.End());
    while (index > 0 && it != end) {
        ++it;
        index--;
    }
    if (it != end) {
        return static_cast<PGUIMenuTreeItem*>(it.Get());
    }
    return 0;
}

// Steps to the next (direction > 0) or previous (direction < 0) sibling that can be chosen, wrapping around
PGUIMenuTreeItem* PGUIMenuTreeItem::ChooseNextItem(int direction)
{
    PGUIMenuTreeItem* item = this;
    do {
        if (direction > 0) {
            if (item == m_pParent->m_oChildren.Tail()) {
                item = static_cast<PGUIMenuTreeItem*>(m_pParent->m_oChildren.Head());
            } else {
                item = static_cast<PGUIMenuTreeItem*>(item->Next());
            }
        } else if (direction < 0) {
            if (item == m_pParent->m_oChildren.Head()) {
                item = static_cast<PGUIMenuTreeItem*>(m_pParent->m_oChildren.Tail());
            } else {
                item = static_cast<PGUIMenuTreeItem*>(item->Prev());
            }
        }
        if ((item->GetState() & 5) == 5) {
            return item;
        }
    } while (item != this);
    return 0;
}

void PGUIMenuTreeItem::RecurseTree(bool (__stdcall* enter)(PGUIMenuTreeItem*, void*), bool (__stdcall* leave)(PGUIMenuTreeItem*, void*),
    bool (__stdcall* filter)(PGUIMenuTreeItem*, void*), void* data)
{
    if (filter != 0 && !filter(this, data)) {
        return;
    }
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_oChildren.Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_oChildren.End());
    while (it != end) {
        PGUIMenuTreeItem* child = static_cast<PGUIMenuTreeItem*>(it.Get());
        ++it;
        if (enter != 0) {
            enter(child, data);
        }
        child->RecurseTree(enter, leave, filter, data);
        if (leave != 0) {
            leave(child, data);
        }
    }
}

PPropertyValue* PGUIPropertyValueFactory::AllocateValueArray(int count)
{
    return new PPropertyValue[count];
}

// One value array per column, each with that column's number of values
PPropertyValue** PGUIPropertyValueFactory::AllocateValueArray(const int counts[], int count)
{
    PPropertyValue** values = new PPropertyValue*[count];
    for (int i = 0; i < count; i++) {
        values[i] = new PPropertyValue[counts[i]];
    }
    return values;
}

void PGUIPropertyValueFactory::AllocateRowData(const int counts[], int count, PPropertyValue**& values, unsigned int*& states)
{
    values = AllocateValueArray(counts, count);
    states = new unsigned int[count];
}

void PGUIPropertyValueFactory::DeallocateValueArray(int count, PPropertyValue** values)
{
    for (int i = 0; i < count; i++) {
        if (values[i] != 0) {
            delete[] values[i];
        }
    }
    delete[] values;
}

PGUIMenuTreeItem::PGUIMenuTreeItem(PGUIMenuTreeItemStyle* style, int parameterCount, unsigned int state)
    : PGUIItemData(parameterCount, state), m_pStyle(style), m_pParent(0)
{
}

PGUIMenuTreeItem::PGUIMenuTreeItem(PGUIMenuTreeItemStyle* style, const Toshi::TLString& label)
    : PGUIItemData(style != 0 ? style->GetParameterCount() : 0, 4), m_pStyle(style), m_pParent(0)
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

// Returns the child item with the label, which is made when there is none yet
PGUIMenuTreeItem* PGUIMenuTreeItem::AddItem(const Toshi::TLString& label, unsigned int state)
{
    PGUIMenuTreeItem* item = FindChildItem(label, false);
    if (item == 0) {
        item = new PGUIMenuTreeItem(m_pStyle, label);
        item->SetState(state);
        AddItem(item);
    }
    return item;
}

// Finds the item by its first parameter value, among the children or in the whole tree below this item
PGUIMenuTreeItem* PGUIMenuTreeItem::FindChildItem(const Toshi::TLString& label, bool recursive)
{
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_oChildren.Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_oChildren.End());
    for (; it != end; ++it) {
        PGUIMenuTreeItem* child = static_cast<PGUIMenuTreeItem*>(it.Get());
        if (child->m_pParameterValues[0] == label) {
            return child;
        }
        if (recursive == true) {
            PGUIMenuTreeItem* found = child->FindChildItem(label, true);
            if (found != 0) {
                return found;
            }
        }
    }
    return 0;
}
