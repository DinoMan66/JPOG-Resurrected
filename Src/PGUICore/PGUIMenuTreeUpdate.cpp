// PGUIMenuTree: shows the dialogs of the menus from the root to the selected item.
#define PGUICORE_EXPORTS
#define PGUIMENUTREEITEM_GETSTYLE_INLINED     // UpdateMenu reads the style in place
#include "PGUIMenuTree.h"
#include "PGUIItemData.h"
#include "PGUIMenuDialog.h"
#include "TGUIScreen.h"
#include "TStack.h"

// One dialog for each menu on the way to the selected item: the last one shows what can be chosen next, the one before it
// is the current menu, and the others are earlier ones
void PGUIMenuTree::UpdateMenu(PGUIMenuTreeItem*)
{
    if (m_pScreen != 0 && m_unk18 != 0) {
        m_pScreen->AllowRolloverUpdate(false);
        Toshi::TCountedStack<PGUIMenuTreeItem*, 8> path;
        PGUIMenuTreeItem* item = m_pSelectedItem;
        if (item == 0) {
            path.Push(0);
            item = m_unk18;
        }
        while (item != m_pRootItem) {
            path.Push(item);
            item = item->GetParent();
        }
        m_pScreen->RequestFocus();
        while (m_oMenus.Count() > 0) {
            PGUIMenuDialog* dialog = m_oMenus.Last();
            if (dialog != 0) {
                DiscardDialog(dialog);
            }
            m_oMenus.Pop();
        }

        while (path.Count() != 0) {
            item = path.Pop();
            if (item != 0) {
                Toshi::TGUIWidget* menuTemplate;
                int level;
                if (path.Count() == 0) {
                    menuTemplate = item->GetStyle()->m_pNextMenuTemplate;
                    level = 2;
                } else if (path.Count() == 1) {
                    menuTemplate = item->GetStyle()->m_pCurrentMenuTemplate;
                    level = 1;
                } else {
                    menuTemplate = item->GetStyle()->m_pPreviousMenuTemplate;
                    level = 0;
                }
                PGUIMenuDialog* dialog;
                if (menuTemplate != 0 && !item->GetChildren().IsEmpty()) {
                    dialog = RecycleDialog(static_cast<PGUIMenuDialog*>(menuTemplate));
                    dialog->m_pMenuTree = this;
                    dialog->m_eDisplayLevel = static_cast<PGUIMenuTreeItemStyle::DisplayLevel>(level);
                    if (level != 2 && path.Peek(1) != 0) {
                        dialog->SetSelectedItem(path.Peek(1));
                    } else {
                        dialog->SetRootItem(item);
                    }
                    if (dialog->GetParentWidget() == 0) {
                        m_pScreen->AddWidget(dialog, 0);
                    }
                    if (level == 1) {
                        dialog->RequestFocus();
                    }
                } else {
                    dialog = 0;
                }
                m_oMenus.Add(dialog);
            } else {
                m_oMenus.Add(0);
            }
        }

        // Each dialog places itself and says where the next one goes
        int x = m_unk68;
        int y = m_unk6C;
        for (Toshi::TArray<PGUIMenuDialog*>::Iterator it = m_oMenus.Begin(); it != m_oMenus.End(); ++it) {
            if (*it != 0) {
                (*it)->UpdatePosition(x, y);
            }
        }
        m_pScreen->AllowRolloverUpdate(true);
    }
}
