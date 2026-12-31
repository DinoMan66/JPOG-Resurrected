// PGUIMenuBar: the buttons of the bar, one for each item of the menu tree's top level.
#define PGUICORE_EXPORTS
#include "PGUIMenuBar.h"
#include "PGUIButton.h"
#include "PGUIItemData.h"
#include "PGUIMenuTree.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

void PGUIMenuBar::UpdateMenu()
{
    Toshi::TSystem::GetCStringPool();
    while (!GetChildren().IsEmpty()) {
        DiscardButton(GetChildren().Head());
    }
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = m_pRootItem->GetChildren().Begin(); it != m_pRootItem->GetChildren().End(); ++it) {
        if (it->GetState() & 4) {
            TGUIWidget* button =
                RecycleButton(static_cast<PGUIMenuTreeItem*>(it.Get())->m_pStyle->GetItemStyle(static_cast<PGUIMenuTreeItemStyle::DisplayLevel>(1)));
            AddWidget(button, false);
            button->SetSizeMode(static_cast<SizeMode>(2), static_cast<SizeMode>(2));
            it->UpdateWidget(button);
            button->SetEnabled((it->GetState() & 1) && (m_pRootItem->GetState() & 1));
            button->SetVisible(true);
            button->SetFocused(false);
        }
    }
    Layout(-1, -1);
    Pack();
}

// A button of the wanted kind that is not in use, or else a new one
Toshi::TGUIWidget* PGUIMenuBar::RecycleButton(Toshi::TGUIStyle* style)
{
    for (Toshi::TNodeList<TGUIWidget>::Iterator it = m_oDiscardedButtons.Begin(); it != m_oDiscardedButtons.End(); ++it) {
        if (style->GetWidgetInfo() == it->GetWidgetInfo()) {
            TGUIWidget* button = m_oDiscardedButtons.Remove(it.Get());
            if (style != button->GetStyle()) {
                button->SetStyle(0);
                button->SetStyle(style);
            }
            button->SetState(static_cast<unsigned int>(-1), static_cast<unsigned int>(STATE_ENABLED | STATE_VISIBLE));
            return button;
        }
    }
    TGUIWidget* button = style->CreateWidget();
    button->SetPlaceMode(static_cast<PlaceMode>(1));
    button->SetState(static_cast<unsigned int>(-1), static_cast<unsigned int>(STATE_ENABLED | STATE_VISIBLE));
    if (button->IsA(PGUIButton::m_sClass)) {
        m_oButtonListeners.Connect(&static_cast<PGUIButton*>(button)->m_oActionEmitter);
    }
    return button;
}

bool PGUIMenuBar::OnButtonAction(PGUIMenuBar* menuBar, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    PGUIMenuTreeItem* item = menuBar->FindItemData(button);
    if (item != 0) {
        menuBar->m_pMenuTree->SetSelectedItem(item);
        menuBar->m_pMenuTree->SelectMenu();
    }
    return true;
}
