// AGUIInputContext::Create: the context menu, a popup with one item for each of the four context buttons.
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGUISystem.h"
#include "AGUIMenuItem.h"
#include "PPropertyValue.h"
#include "TGUIScreen.h"
#include "TLString.h"
#include "TNewDelete.h"

void AGUIInputContext::Create()
{
    m_pMenu = new AGUIMenu;
    m_pMenu->SetInterface(m_pScreen->GetInterface());
    m_pMenu->SetScreen(m_pScreen);
    m_pMenu->CreateMenuStyleGroup("CurrentDiscItem", "CurrentDiscItemSelected", "NextItem", 0, "CurrentDiscMenu", "NextMenuTemplate");
    m_pMenu->CreateMenuStyleGroup("CurrentDiscItemNoIcon", "CurrentDiscItemNoIconSelected", "NextItem", 0, "CurrentDiscMenu", "NextMenuTemplate");
    PGUIMenuTreeItemStyle* style =
        m_pMenu->CreateMenuStyleGroup("CurrentItem", "CurrentItemSelected", "NextItem", 0, "CurrentPopupMenu", "NextMenuTemplate");
    m_oActionListener.Connect(m_pMenu->GetActionEmitter(), this, OnActionEvent, 0);
    Toshi::TLString hints[2];
    PGUIMenuTreeItem* popup =
        new AGUIMenuItem(style, Toshi::TPCString(), hints, PPropertyValue(Toshi::TLString()), static_cast<AGUIMenuItem::ItemType>(2), 5);
    m_pMenu->GetRootItem()->PGUIMenuTreeItem::AddItem(popup);
    popup->AddItem(new AGUIMenuItem(style, Toshi::TPCString(), hints, PPropertyValue(Toshi::TLString()), static_cast<AGUIMenuItem::ItemType>(2), 5));
    popup->AddItem(new AGUIMenuItem(style, Toshi::TPCString(), hints, PPropertyValue(Toshi::TLString()), static_cast<AGUIMenuItem::ItemType>(2), 5));
    popup->AddItem(new AGUIMenuItem(style, Toshi::TPCString(), hints, PPropertyValue(Toshi::TLString()), static_cast<AGUIMenuItem::ItemType>(2), 5));
    popup->AddItem(new AGUIMenuItem(style, Toshi::TPCString(), hints, PPropertyValue(Toshi::TLString()), static_cast<AGUIMenuItem::ItemType>(2), 5));
}
