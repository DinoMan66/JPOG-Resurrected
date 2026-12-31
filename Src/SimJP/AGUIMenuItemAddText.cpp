// AGUIMenuItem::AddItem with a text: one item for each text.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "AGUIMenuItem.h"
#include "TLString.h"
#include "TNewDelete.h"

AGUIMenuItem* AGUIMenuItem::AddItem(const Toshi::TLString& text, ItemType type, unsigned int state)
{
    AGUIMenuItem* item = static_cast<AGUIMenuItem*>(PGUIMenuTreeItem::FindChildItem(text, false));
    if (item == 0)
    {
        Toshi::TLString hints[NUM_HINT_TYPES];
        item = new AGUIMenuItem(GetStyle(), Toshi::TPCString(), hints, PPropertyValue(text), PPropertyValue(), type, state);
        item->m_pParent = this;
        m_oChildren.InsertTail(item);
    }
    return item;
}
