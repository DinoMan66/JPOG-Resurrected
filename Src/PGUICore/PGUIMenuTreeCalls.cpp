// PGUIMenuTree: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PGUICORE_EXPORTS
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "PGUIMenuTree.h"
#include "TNewDelete.h"
#include "PGUIItemData.h"
#include "PGUIMenuDialog.h"
#include "TGUIScreen.h"
#include "TSystem.h"
#include "TGUISoundFactory.h"
#include "TGUIInterface.h"
#include "TGUIAudioContext.h"
#include "PPropertyName.h"
#include "TGUIActionEvent.h"

// Replaces the whole tree by an empty root item
void PGUIMenuTree::Reset()
{
    if (m_pRootItem != 0) {
        delete m_pRootItem;
    }
    m_pRootItem = new PGUIMenuTreeItem(0, Toshi::TLString());
}

// Opens the menu that holds the children of the item and takes over the screen's input; false when the item has none
bool PGUIMenuTree::InvokeMenu(PGUIMenuTreeItem* item, int arg1, int arg2)
{
    PGUIMenuTreeItem* child = item->ChooseChildItem();
    if (child != 0) {
        m_bInvoked = true;
        m_unk68 = arg1;
        m_unk6C = arg2;
        m_unk14 = child->GetParent();
        SetSelectedItem(child);
        DeselectMenu();
        m_pScreen->PushInputManager(this);
        return true;
    }
    return false;
}

// The copy has its own items, but none of the open menus
PGUIMenuTree::PGUIMenuTree(const PGUIMenuTree& other)
    : TGUIDeserialisable(other), m_pInterface(other.m_pInterface), m_pScreen(other.m_pScreen),
      m_pRootItem(static_cast<PGUIMenuTreeItem*>(other.m_pRootItem->Clone())), m_unk18(0), m_pSelectedItem(0),
      m_iMarginLeft(other.m_iMarginLeft), m_iMarginRight(other.m_iMarginRight), m_iMarginTop(other.m_iMarginTop),
      m_iMarginBottom(other.m_iMarginBottom), m_bUnk64(false), m_bInvoked(false), m_unk70(this), m_unk7C(this), m_unk88(this)
{
}

// Opens the menu below the selected item, or tells the listeners that the item was chosen unless one of them forbids it
void PGUIMenuTree::SelectMenu()
{
    if (m_pSelectedItem == 0) {
        return;
    }
    if (m_pSelectedItem->GetChildren().Count() > 0) {
        if (!m_bInvoked) {
            InvokeMenu(m_pSelectedItem, 0, 0);
        }
        DescendMenu();
    } else if ((m_pSelectedItem->GetState() & 5) == 5) {
        PreSelectionEvent selection;
        selection.m_pItem = m_pSelectedItem;
        selection.m_bAllowed = true;
        m_unk70.Throw(&selection);
        if (selection.m_bAllowed == true) {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            m_pScreen->GetAudioContext()->PlaySound(
                m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("select"))));
            Toshi::TGUIActionEvent event;
            event.m_unk0 = 0;
            m_unk7C.Throw(&event);
        } else {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            m_pScreen->GetAudioContext()->PlaySound(
                m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("select_fail"))));
        }
    }
}
