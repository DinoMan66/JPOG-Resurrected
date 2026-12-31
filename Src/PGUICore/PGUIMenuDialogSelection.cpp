// PGUIMenuDialog: the size of the dialog, its input and the selected button.
#define PGUICORE_EXPORTS
#include "PGUIMenuDialog.h"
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

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

void PGUIMenuDialog::Layout(short width, short height)
{
    SetLayoutValid(true);
    LayoutChildren(width, height);
    if (GetSizeModeHoriz() == 0 && GetSizeModeVert() == 0) {
        return;
    }
    int layoutWidth = GetWidth();
    int layoutHeight = GetHeight();
    if (GetStyle() != 0) {
        int componentWidth = 0;
        int componentHeight = 0;
        if (GetStyle()->GetComponentPreferredSize(0, GetParameterValues(), componentWidth, componentHeight)) {
            layoutWidth = Max(layoutWidth, componentWidth);
            layoutHeight = Max(layoutHeight, componentHeight);
        }
        if (GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), componentWidth, componentHeight)) {
            layoutWidth = Max(layoutWidth, componentWidth);
            layoutHeight = Max(layoutHeight, componentHeight);
        }
    }
    if (GetSizeModeHoriz() != 0) {
        SetWidth(layoutWidth);
    }
    if (GetSizeModeVert() != 0) {
        SetHeight(layoutHeight);
    }
}

// The four directions, then select and back
bool PGUIMenuDialog::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonPress(event, doodad) == true) {
        return true;
    }
    if (doodad & 0x200) {
        event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.25f);
        m_pMenuTree->ScrollMenu(-1);
        return true;
    }
    if (doodad & 0x800) {
        event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.25f);
        m_pMenuTree->ScrollMenu(1);
        return true;
    }
    if (doodad & 0x400) {
        m_pMenuTree->DescendMenu();
        return true;
    }
    if (doodad & 0x1000) {
        m_pMenuTree->AscendMenu();
        return true;
    }
    if (doodad & 1) {
        if (m_pSelectedItem == 0 && m_unkCC != 0) {
            m_pMenuTree->BackMenu();
        } else {
            m_pMenuTree->SelectMenu();
        }
        return true;
    }
    if (doodad & 2) {
        m_pMenuTree->BackMenu();
        return true;
    }
    return false;
}

// The buttons are in the order of the visible items
void PGUIMenuDialog::SetSelectedItem(PGUIMenuTreeItem* item)
{
    m_pRootItem = item->GetParent();
    m_pSelectedItem = item;
    UpdateMenu();
    Toshi::TNodeList<PGUIItemData>::Iterator it = m_pRootItem->GetChildren().Begin();
    TGUIWidget* button = m_pMenuPanel->GetChildren().Head();
    TGUIWidget* selectedButton = 0;
    for (; it != m_pRootItem->GetChildren().End(); ++it) {
        if (it->GetState() & 4) {
            TGUIWidget* itemButton = button;
            if (button != 0) {
                button = button->Next();
            }
            if (it == item) {
                selectedButton = itemButton;
            }
        }
    }
    m_pSelectedButton = selectedButton;
    SetSelectedButton(selectedButton);
}

void PGUIMenuDialog::SetSelectedButton(TGUIWidget* button)
{
    if (button != 0) {
        UpdateSelection();
        if (m_unkC8 != 0) {
            m_pSelectedItem->UpdateWidget(m_unkC8);
            m_unkC8->SetVisible(true);
        }
        if (m_unkCC != 0) {
            m_unkCC->SetVisible(false);
        }
    } else {
        if (m_unkC8 != 0) {
            m_unkC8->SetVisible(false);
        }
        if (m_unkCC != 0) {
            m_unkCC->SetVisible(true);
            m_unkCC->SetFocused(IsFocused());
        }
    }
    Layout(-1, -1);
    Pack();
}

// The selected button is as wide as the dialog and stays in the middle of its row
void PGUIMenuDialog::UpdateSelection()
{
    if (m_pSelectedButton != 0) {
        m_pSelectedButton->SetFocused(IsFocused());
        int height = m_pSelectedButton->GetHeight();
        m_pSelectedButton->SetStyle(m_pSelectedItem->m_pStyle->GetSelectedItemStyle(m_eDisplayLevel));
        m_pSelectedButton->Layout(-1, -1);
        m_pSelectedButton->SetFixedSize(Max(m_pSelectedButton->GetWidth(), GetWidth()), m_pSelectedButton->GetHeight());
        m_pSelectedButton->SetPosition(m_pSelectedButton->GetXPos(), m_pSelectedButton->GetYPos() + (height - m_pSelectedButton->GetHeight()) / 2);
        m_pSelectedButton->Pack();
    }
}

// A button of the wanted kind that is not in use, or else a new one
Toshi::TGUIWidget* PGUIMenuDialog::RecycleButton(Toshi::TGUIStyle* style)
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

bool PGUIMenuDialog::OnButtonAction(PGUIMenuDialog* menuDialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    if (menuDialog->FindItemData(button) != 0) {
        menuDialog->m_pMenuTree->SelectMenu();
    }
    return true;
}
