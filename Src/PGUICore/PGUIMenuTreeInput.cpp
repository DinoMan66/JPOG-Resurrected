// PGUIMenuTree: moves through the levels of the menu, each move with its sound.
#define PGUICORE_EXPORTS
#include "PGUIMenuTree.h"
#include "PGUIItemData.h"
#include "PGUIMenuDialog.h"
#include "PPropertyName.h"
#include "TGUIActionEvent.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

PGUIMenuTreeItemStyle* PGUIMenuTree::CreateItemStyleGroup(const char* currentStyle, const char* selectedStyle, const char* nextStyle)
{
    Toshi::TGUIInterface* gui = GetInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    PGUIMenuTreeItemStyle* style = new PGUIMenuTreeItemStyle(gui->FindStyleInstance(pool->Get(currentStyle)), gui->FindStyleInstance(pool->Get(selectedStyle)),
                                                             gui->FindStyleInstance(pool->Get(nextStyle)), 0, 0, 0);
    m_oItemStyles.InsertTail(style);
    return style;
}

void PGUIMenuTree::ScrollMenu(int direction)
{
    if (m_pSelectedItem != 0) {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        m_pScreen->GetAudioContext()->PlaySound(
            m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("navigate"))));
        SetSelectedItem(m_pSelectedItem->ChooseNextItem(direction));
    }
}

void PGUIMenuTree::DescendMenu()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (m_pSelectedItem != 0 && (m_pSelectedItem->GetState() & 5) == 5 && m_pSelectedItem->m_oChildren.Count() > 0) {
        PGUIMenuTreeItem* child = static_cast<PGUIMenuTreeItem*>(m_pSelectedItem->m_oChildren.Head());
        if ((child->GetState() & 5) != 5) {
            child = child->ChooseNextItem(1);
        }
        if (child != 0) {
            m_pScreen->GetAudioContext()->PlaySound(
                m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("descend"))));
            SetSelectedItem(child);
            return;
        }
    }
    m_pScreen->GetAudioContext()->PlaySound(
        m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("descend_fail"))));
}

void PGUIMenuTree::AscendMenu()
{
    if (m_unk18 != 0) {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        if (m_unk18 != m_unk14) {
            m_pScreen->GetAudioContext()->PlaySound(
                m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("ascend"))));
            SetSelectedItem(m_unk18);
        } else {
            m_pScreen->GetAudioContext()->PlaySound(
                m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("ascend_fail"))));
        }
    }
}

// From the level where the menu was opened, back closes it
void PGUIMenuTree::BackMenu()
{
    if (m_unk18 != 0) {
        if (m_unk18 != m_unk14) {
            AscendMenu();
        } else {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            m_pScreen->GetAudioContext()->PlaySound(
                m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("exit"))));
            Toshi::TGUIActionEvent event;
            event.m_unk0 = 1;
            m_unk7C.Throw(&event);
        }
    }
}

// Only the menus get the input; a click beside them closes the menu
bool PGUIMenuTree::DoButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (doodad & 0x4000) {
        Toshi::TGUIWidget* widget = m_pScreen->GetWidgetUnderPointer();
        for (int i = 0; i < m_oMenus.Count(); i++) {
            if (m_oMenus[i]->IsAncestorOf(widget)) {
                return static_cast<Toshi::TGUIInputManager*>(m_pScreen)->DoButtonPress(event, doodad);
            }
        }
        Toshi::TGUIActionEvent action;
        action.m_unk0 = 1;
        m_unk7C.Throw(&action);
        return true;
    }
    if (doodad & 0x8000) {
        Toshi::TGUIActionEvent action;
        action.m_unk0 = 1;
        m_unk7C.Throw(&action);
        return true;
    }
    if (doodad & 2) {
        BackMenu();
        return true;
    }
    Toshi::TGUIWidget* focusedWidget = m_pScreen->GetFocusedWidget();
    for (int i = 0; i < m_oMenus.Count(); i++) {
        if (m_oMenus[i]->IsAncestorOf(focusedWidget) || focusedWidget == m_oMenus[i]) {
            return static_cast<Toshi::TGUIInputManager*>(m_pScreen)->DoButtonPress(event, doodad);
        }
    }
    return true;
}

void PGUIMenuTree::DoRolloverUpdate()
{
    if (m_bUnk64 == true) {
        return;
    }
    int x;
    int y;
    Toshi::TGUIWidget* widget = m_pScreen->HitTestDeepest(m_pScreen->GetPointerPositionX(), m_pScreen->GetPointerPositionY(), x, y, 0, 0);
    if (widget != 0) {
        for (int i = 0; i < m_oMenus.Count(); i++) {
            if (m_oMenus[i]->IsAncestorOf(widget)) {
                m_pScreen->RefreshPointerPosition(widget, x, y);
                PGUIMenuTreeItem* item = m_oMenus[i]->FindItemData(widget);
                if (item != m_pSelectedItem && item != 0 && (item->GetState() & 5) == 5) {
                    SetSelectedItem(item);
                }
                return;
            }
        }
        m_pScreen->RefreshPointerPosition(m_pScreen, m_pScreen->GetPointerPositionX(), m_pScreen->GetPointerPositionY());
    }
}

void PGUIMenuTree::FlushOldDialogs()
{
    while (m_oMenus.Count() > 0) {
        PGUIMenuDialog* dialog = m_oMenus.Last();
        if (dialog != 0) {
            DiscardDialog(dialog);
        }
        m_oMenus.Pop();
    }
    m_oMenus.Clear();
    m_oDiscardedDialogs.DeleteAll();
}

// A dialog like this one that is not in use, or else a copy of it
PGUIMenuDialog* PGUIMenuTree::RecycleDialog(PGUIMenuDialog* dialog)
{
    for (Toshi::TNodeList<Toshi::TGUIWidget>::Iterator it = m_oDiscardedDialogs.Begin(); it != m_oDiscardedDialogs.End(); ++it) {
        if (dialog->GetName() == it->GetName()) {
            return static_cast<PGUIMenuDialog*>(m_oDiscardedDialogs.Remove(it.Get()));
        }
    }
    return dialog->Clone();
}

PGUIMenuTreeItemStyle* PGUIMenuTree::CreateMenuStyleGroup(const char* currentStyle, const char* selectedStyle, const char* nextStyle,
                                                          const char* previousMenu, const char* currentMenu, const char* nextMenu)
{
    Toshi::TGUIInterface* gui = GetInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    PGUIMenuTreeItemStyle* style = new PGUIMenuTreeItemStyle(gui->FindStyleInstance(pool->Get(currentStyle)), gui->FindStyleInstance(pool->Get(selectedStyle)),
                                                             gui->FindStyleInstance(pool->Get(nextStyle)), gui->FindTopLevelInstance(pool->Get(previousMenu), 0),
                                                             gui->FindTopLevelInstance(pool->Get(currentMenu), 0), gui->FindTopLevelInstance(pool->Get(nextMenu), 0));
    m_oItemStyles.InsertTail(style);
    return style;
}
