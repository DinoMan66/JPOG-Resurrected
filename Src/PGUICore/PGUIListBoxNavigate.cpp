// PGUIListBox: the widgets of the items, and moving the choice along the list.
#define PGUICORE_EXPORTS
#include "PGUIListBox.h"
#include "PGUIItemData.h"
#include "PGUIListItem.h"
#include "PPropertyName.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TSystem.h"

// Moves the choice by "steps" items. The list scrolls when the next item but one is not visible.
bool PGUIListBox::Navigate(Toshi::TInputInterface::InputEvent* event, int steps)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (m_pSelectedItem != 0) {
        switch (steps) {
        default:
            if (steps > 1) {
                PGUIItemData* item = m_pSelectedItem;
                while (steps-- > 0 && item->Next() != 0 && item->Next() != m_oItemData.End()) {
                    item = item->Next();
                }
                GetScreen()->GetAudioContext()->PlaySound(
                    m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("increment"))));
                SelectItemImpl(item);
                RefreshItemList();
                event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
                return true;
            } else if (steps < -1) {
                PGUIItemData* item = m_pSelectedItem;
                while (steps++ < 0 && item->Prev() != 0 && item->Prev() != m_oItemData.End()) {
                    item = item->Prev();
                }
                GetScreen()->GetAudioContext()->PlaySound(
                    m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement"))));
                SelectItemImpl(item);
                RefreshItemList();
                event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
                return true;
            }
            break;
        case 1:
            if (m_pSelectedItem->Next() != 0 && m_pSelectedItem->Next() != m_oItemData.End()) {
                GetScreen()->GetAudioContext()->PlaySound(
                    m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("increment"))));
                if (m_pSelectedWidget->m_iIndex == m_iNumVisibleItems - 2 && m_pSelectedItem->Next()->Next() != 0
                    && m_pSelectedItem->Next()->Next() != m_oItemData.End()) {
                    SetFirstItem(m_pFirstItem->Next());
                }
                SelectItemImpl(m_pSelectedItem->Next());
                RefreshItemList();
                event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
            } else {
                GetScreen()->GetAudioContext()->PlaySound(
                    m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement_fail"))));
            }
            return true;
        case -1:
            if (m_pSelectedItem->Prev() != 0 && m_pSelectedItem->Prev() != m_oItemData.End()) {
                GetScreen()->GetAudioContext()->PlaySound(
                    m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement"))));
                if (m_pSelectedWidget->m_iIndex == 1 && m_pSelectedItem->Prev()->Prev() != 0
                    && m_pSelectedItem->Prev()->Prev() != m_oItemData.End()) {
                    SetFirstItem(m_pSelectedItem->Prev()->Prev());
                }
                SelectItemImpl(m_pSelectedItem->Prev());
                RefreshItemList();
                event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
            } else {
                GetScreen()->GetAudioContext()->PlaySound(
                    m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement_fail"))));
            }
            return true;
        }
    }
    return false;
}

// Makes as many item widgets as fit into the list and puts them into rows and columns. Those left over are hidden.
void PGUIListBox::GenerateItemList()
{
    if (GetStyle() == 0 || m_pListItemStyle == 0) {
        return;
    }
    if (!m_oItemData.IsEmpty() && m_pSelectedItem == 0) {
        SelectItemImpl(m_oItemData.Head());
    }
    int left;
    int top;
    int width;
    int height;
    GetComponentInteriorBBox(1, left, top, width, height);

    // The first widget shows how large an item is
    Toshi::TGUIWidget* widget;
    if (m_unkD4 == 0) {
        widget = MakeNewItem();
        AddWidget(widget, 0);
        if (m_pBlankItem != 0) {
            m_pBlankItem->UpdateWidget(widget);
        }
        m_unkD4 = 1;
    } else {
        widget = GetFirstItemWidget();
    }
    widget->Layout(-1, -1);
    widget->Pack();
    widget->SetPosition(left, top);
    switch (m_eArrangeMode) {
    case 0:
        widget->SetHeight(height);
        break;
    case 1:
        widget->SetWidth(width);
        break;
    }
    if (widget->GetSizeModeHoriz() == SIZE_MODE_2) {
        widget->SetWidth(width);
    }
    if (widget->GetSizeModeVert() == SIZE_MODE_2) {
        widget->SetHeight(height);
    }
    m_iItemWidth = widget->GetWidth();
    m_iItemHeight = widget->GetHeight();
    if (m_iItemWidth <= 0 || m_iItemHeight <= 0) {
        return;
    }

    int columns = 1;
    int rows = 1;
    switch (m_eArrangeMode) {
    case 0:
        columns = width / m_iItemWidth;
        rows = 1;
        break;
    case 1:
        columns = 1;
        rows = height / m_iItemHeight;
        break;
    case 2:
        columns = width / m_iItemWidth;
        rows = height / m_iItemHeight;
        break;
    }
    int count = rows * columns;
    if (count == 0) {
        widget->SetVisible(false);
    } else {
        for (int i = GetChildCount(); i < count; i++) {
            AddWidget(MakeNewItem(), 0);
        }
    }

    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator it = GetFirstItemWidget();
    int y = top;
    for (int row = 0; row < rows; row++) {
        int x = left;
        for (int column = 0; column < columns; column++) {
            it->SetPosition(x, y);
            it->SetSize(m_iItemWidth, m_iItemHeight);
            it->SetVisible(true);
            x += m_iItemWidth;
            ++it;
        }
        y += m_iItemHeight;
    }
    for (; it != GetChildren().End(); ++it) {
        it->SetVisible(false);
    }
    m_unkD4 = count;
    m_iNumVisibleItems = count;
    m_iColumnCount = columns;
    m_unkDC = rows;
}
