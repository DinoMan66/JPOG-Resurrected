// PGUIMenuDialog::UpdateMenu (it calls functions of the class out of line, TU-split rule).
#define PGUICORE_EXPORTS
#define PGUIMENUTREEITEM_GETSTYLE_INLINED     // UpdateMenu reads the style in place
#define TOSHI_STRING_DTOR_INLINED
#include "PGUIMenuDialog.h"
#include "PGUIItemData.h"
#include "PGUIMenuTree.h"
#include "TGUIStyle.h"
#include "TNewDelete.h"
#include "TSystem.h"

// One button for each visible item of the menu
void PGUIMenuDialog::UpdateMenu()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oMenuBucket(pool->Get("_MenuBucket"));
    static Toshi::TPCString s_oMenuHeading(pool->Get("_MenuHeading"));
    static Toshi::TPCString s_oItemSelected(pool->Get("_ItemSelected"));
    static Toshi::TPCString s_oItemBack(pool->Get("_ItemBack"));
    if (m_pMenuPanel == 0) {
        m_pMenuPanel = FindNamedChild(s_oMenuBucket);
    }
    if (m_unkC4 == 0) {
        m_unkC4 = FindNamedChild(s_oMenuHeading);
    }
    if (m_unkC8 == 0) {
        m_unkC8 = FindNamedChild(s_oItemSelected);
    }
    if (m_unkCC == 0) {
        m_unkCC = FindNamedChild(s_oItemBack);
    }
    if (m_unkC4 != 0) {
        m_pRootItem->UpdateWidget(m_unkC4);
    }
    while (!m_pMenuPanel->GetChildren().IsEmpty()) {
        DiscardButton(m_pMenuPanel->GetChildren().Head());
    }
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = m_pRootItem->GetChildren().Begin(); it != m_pRootItem->GetChildren().End(); ++it) {
        PGUIMenuTreeItem* item = static_cast<PGUIMenuTreeItem*>(it.Get());
        if ((item->GetState() & 4) != 0) {
            Toshi::TGUIWidget* button = RecycleButton(item->GetStyle()->GetItemStyle(m_eDisplayLevel));
            m_pMenuPanel->AddWidget(button, 0);
            button->SetSizeMode(Toshi::TGUIWidget::SIZE_MODE_2, Toshi::TGUIWidget::SIZE_MODE_2);
            item->UpdateWidget(button);
            bool enabled = (item->GetState() & 1) != 0 && (m_pRootItem->GetState() & 1) != 0;
            button->SetState(1, enabled);
            button->SetState(4, true);
            button->SetState(2, false);
        }
    }
    Layout(-1, -1);
    Pack();
}
