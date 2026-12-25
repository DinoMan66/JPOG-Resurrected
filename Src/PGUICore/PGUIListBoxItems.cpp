// PGUIListBox: the size of its parts, the items and the choice of one of them.
#define PGUICORE_EXPORTS
#include "PGUIListBox.h"
#include "PGUIItemChangeEvent.h"
#include "PGUIItemData.h"
#include "PGUIListItem.h"
#include "PGUISliderBar.h"
#include "PPropertyName.h"
#include "TGUIActionEvent.h"
#include "TGUIInputContext.h"
#include "TGUIWidgetAction.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TGUIComponentCache.h"

// Parts 2 and 3 are the arrows before and after the list, part 1 is the list itself
void PGUIListBox::Pack()
{
    int backWidth = 0;
    int backHeight = 0;
    int forwardWidth = 0;
    int forwardHeight = 0;
    if (GetStyle() != 0) {
        GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), backWidth, backHeight);
        GetStyle()->GetComponentPreferredSize(3, GetParameterValues(), forwardWidth, forwardHeight);
    }
    int x;
    int y;
    int width;
    int height;
    if (m_eArrangeMode == 0) {
        SetComponentBBox(2, 0, 0, backWidth, GetHeight());
        SetComponentBBox(3, GetWidth() - forwardWidth, 0, forwardWidth, GetHeight());
        x = backWidth;
        y = 0;
        width = GetWidth() - (backWidth + forwardWidth);
        height = GetHeight();
    } else {
        SetComponentBBox(2, 0, 0, GetWidth(), backHeight);
        SetComponentBBox(3, 0, GetHeight() - forwardHeight, GetWidth(), forwardHeight);
        x = 0;
        y = backHeight;
        width = GetWidth();
        height = GetHeight() - (backHeight + forwardHeight);
    }
    SetComponentBBox(1, x, y, width, height);
    SetComponentBBox(0, 0, 0, GetWidth(), GetHeight());
    SetComponentBBox(4, 0, 0, GetWidth(), GetHeight());
    GenerateItemList();
    RefreshItemList();
    SetValidated(true);
}

void PGUIListBox::SetScrollBarStyle(Toshi::TGUIStyle* style)
{
    if (style != m_pScrollBarStyle) {
        PGUISliderBar* scrollBar = GetScrollBar();
        if (scrollBar != 0) {
            RemoveWidget(scrollBar);
        }
        delete scrollBar;
        m_pScrollBarStyle = style;
        if (style != 0) {
            TGUIWidget* widget = static_cast<TGUIWidget*>(style->GetWidgetInfo()->GetTClass()->CreateObject());
            widget->Create(GetInterface(), style, Toshi::TPCString());
            widget->SetSizeMode(static_cast<SizeMode>(2), static_cast<SizeMode>(2));
            widget->SetEnabled(true);
            widget->SetVisible(true);
            m_bHasScrollBar = true;
            m_iFirstItemWidget = 1;
        } else {
            m_bHasScrollBar = false;
            m_iFirstItemWidget = 0;
        }
    }
}

// Selection mode bit 0: items that can be selected answer; bit 1: the others too
void PGUIListBox::HitSelectedItem()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (m_pSelectedItem != 0 && (((m_pSelectedItem->GetState() & 1) && (m_eSelectionMode & 1)) || (!(m_pSelectedItem->GetState() & 1) && (m_eSelectionMode & 2)))) {
        GetScreen()->GetAudioContext()->PlaySound(
            m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("select"))));
        Toshi::TGUIActionEvent event;
        event.m_unk0 = 0;
        m_oSelectEmitter.Throw(&event);
    } else {
        GetScreen()->GetAudioContext()->PlaySound(
            m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("select_fail"))));
    }
}

bool PGUIListBox::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonPress(event, doodad) == true || DoButtonEvent(event, doodad)) {
        return true;
    }
    if (doodad & 1) {
        HitSelectedItem();
        return true;
    }
    if (doodad & 0x4000) {
        Toshi::TGUIScreen* screen = GetScreen();
        int x;
        int y;
        TransformDeviceToWidget(screen->GetPointerPositionX(), screen->GetPointerPositionY(), x, y);
        if (GetComponentBBox(2).Contains(x, y)) {
            Navigate(event, -1);
        } else if (GetComponentBBox(3).Contains(x, y)) {
            Navigate(event, 1);
        } else {
            SelectItemAtPoint(x, y);
            HitSelectedItem();
        }
        return true;
    }
    return false;
}

void PGUIListBox::NotifyFocusGained(TGUIWidget* widget, TGUIWidget* from)
{
    if (widget == this) {
        if (m_pSelectedItem == 0 && m_pFirstItem != 0) {
            SelectItemImpl(m_pFirstItem);
            RefreshItemList();
        }
        if (m_pSelectedWidget != 0) {
            m_pSelectedWidget->SetFocused(true);
        }
    } else if (this == widget->GetParentWidget()) {
        if (widget->IsA(PGUIListItem::m_sClass)) {
            PGUIItemData* item = FindWidgetItem(static_cast<PGUIListItem*>(widget));
            if (item != m_pSelectedItem) {
                SelectItemImpl(item);
                RefreshItemList();
            }
        }
    }
    TGUIWidget::NotifyFocusGained(widget, from);
}

Toshi::TGUIWidget* PGUIListBox::MakeNewItem()
{
    if (m_pListItemStyle != 0) {
        TGUIWidget* widget = static_cast<TGUIWidget*>(m_pListItemStyle->GetWidgetInfo()->GetTClass()->CreateObject());
        widget->Create(GetInterface(), m_pListItemStyle, Toshi::TPCString());
        widget->Layout(-1, -1);
        widget->Pack();
        widget->SetEnabled(true);
        widget->SetVisible(true);
        return widget;
    }
    return 0;
}

// The item next to the removed one takes its place as the selected item and as the first one
void PGUIListBox::RemoveItemImpl(PGUIItemData* item)
{
    if (m_pSelectedItem == item) {
        if (m_pSelectedItem->Next() != m_oItemData.End()) {
            SelectItemImpl(m_pSelectedItem->Next());
        } else if (m_pSelectedItem->Prev() != m_oItemData.End()) {
            SelectItemImpl(m_pSelectedItem->Prev());
        } else {
            SelectItemImpl(0);
        }
    }
    if (!IsState(STATE_SCROLLABLE_FORWARD) && IsState(STATE_SCROLLABLE_BACKWARD) == true && m_pFirstItem != item) {
        m_pFirstItem = m_pFirstItem->Prev();
    } else if (m_pFirstItem == item) {
        if (m_pFirstItem->Next() != m_oItemData.End()) {
            m_pFirstItem = m_pFirstItem->Next();
        } else if (m_pFirstItem->Prev() != m_oItemData.End()) {
            m_pFirstItem = m_pFirstItem->Prev();
        } else {
            m_pFirstItem = 0;
        }
    }
    m_oItemData.Remove(item);
    delete item;
}

void PGUIListBox::SelectItemImpl(PGUIItemData* item)
{
    if (m_pSelectedItem != item) {
        if (item == m_oItemData.End()) {
            item = 0;
        }
        if (m_pSelectedItem != 0) {
            m_pSelectedItem->RemoveState(0x10);
        }
        m_pSelectedItem = item;
        m_pSelectedWidget = 0;
        if (item != 0) {
            item->AddState(0x10);
            EnsureVisibleImpl(m_pSelectedItem);
        }
        for (Toshi::TGUIWidgetAction* action = GetActionList().Head(); action != GetActionList().End(); action = action->Next()) {
            action->SetEnabled(m_pSelectedItem != 0 && (m_pSelectedItem->GetState() & 1));
        }
        if (GetScreen() != 0) {
            GetScreen()->GetInputContext()->UpdateStatusDisplay();
        }
        Toshi::PGUIItemChangeEvent event;
        event.m_pItem = m_pSelectedItem;
        m_oItemChangeEmitter.Throw(&event);
    }
}
