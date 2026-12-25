// PGUIListBox: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PGUICORE_EXPORTS
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "PGUISliderBar.h"
#include "PGUIListItem.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"


void PGUIListBox::Set_scrollbarpos_property(const PPropertyValue& value)
{
    SetScrollBarPosition(value.GetInteger());
}

void PGUIListBox::SelectItemAtPoint(int x, int y)
{
    Toshi::TGUIWidget* widget = GetChildAtPoint(x, y, 4, 4);
    PGUIItemData* item = 0;
    if (widget != 0) {
        item = FindWidgetItem(static_cast<PGUIListItem*>(widget));
    }
    SelectItemImpl(item);
    RefreshItemList();
}

// Scrolls the list so that the item is visible: an item above the first one becomes the first item, an item
// below the visible ones becomes the last visible item
void PGUIListBox::EnsureVisibleImpl(PGUIItemData* item)
{
    if (FindItemWidget(item)) {
        return;
    }
    Toshi::TNodeList<PGUIItemData>::Iterator it(item);
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_oItemData.End());
    for (; end != it; ++it) {
        if (it.Get() == m_pFirstItem) {
            m_pFirstItem = item;
            return;
        }
    }
    m_pFirstItem = item;
    for (int i = 0; i < m_unkD4 - 1; i++) {
        m_pFirstItem = m_pFirstItem->Prev();
    }
}

// Only a style made for slider bars is accepted
void PGUIListBox::SetScrollBarStyle(const Toshi::TPCString& name)
{
    Toshi::TGUIStyle* style = GetInterface()->FindStyleInstance(name);
    if (style->GetWidgetInfo()->GetTClass()->IsA(PGUISliderBar::m_sClass)) {
        SetScrollBarStyle(style);
    }
}

// Only a style made for list items is accepted, or none
void PGUIListBox::SetListItemStyle(const Toshi::TPCString& name)
{
    Toshi::TGUIStyle* style = GetInterface()->FindStyleInstance(name);
    if (style == 0 || style->GetWidgetInfo()->GetTClass()->IsA(PGUIListItem::m_sClass)) {
        SetListItemStyle(style);
    }
}
