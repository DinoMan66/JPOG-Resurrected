// PGUIListBox: the size of its parts, the widgets of the visible items and the keys that move through them.
#define PGUICORE_EXPORTS
#include "PGUIListBox.h"
#include "PGUIItemData.h"
#include "PGUIListItem.h"
#include "PPropertyName.h"
#include "TGUIComponentInfo.h"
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

void PGUIListBox::Layout(short width, short height)
{
    SetLayoutValid(true);
    if (GetSizeModeHoriz() == 0 && GetSizeModeVert() == 0) {
        return;
    }
    int layoutWidth = 0;
    int layoutHeight = 0;
    if (GetStyle() != 0) {
        int componentWidth = 0;
        int componentHeight = 0;
        if (GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), componentWidth, componentHeight)) {
            if (m_eArrangeMode == 0) {
                layoutWidth += componentWidth;
                layoutHeight = Max(layoutHeight, componentHeight);
            } else {
                layoutWidth = Max(layoutWidth, componentWidth);
                layoutHeight += componentHeight;
            }
        }
        if (GetStyle()->GetComponentPreferredSize(3, GetParameterValues(), componentWidth, componentHeight)) {
            if (m_eArrangeMode == 0) {
                layoutWidth += componentWidth;
                layoutHeight = Max(layoutHeight, componentHeight);
            } else {
                layoutWidth = Max(layoutWidth, componentWidth);
                layoutHeight += componentHeight;
            }
        }
        if (GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), componentWidth, componentHeight)) {
            if (m_eArrangeMode == 0) {
                layoutWidth += componentWidth;
                layoutHeight = Max(layoutHeight, componentHeight);
            } else {
                layoutWidth = Max(layoutWidth, componentWidth);
                layoutHeight += componentHeight;
            }
        }
        if (GetStyle()->GetComponentPreferredSize(0, GetParameterValues(), componentWidth, componentHeight)) {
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

// Makes the list box as large as itemCount of its items; without a blank item they get the size of the largest one
void PGUIListBox::SizeToFit(int itemCount)
{
    RefreshItemList();
    int x;
    int y;
    int width;
    int height;
    GetComponentInteriorBBox(1, x, y, width, height);
    int fitWidth;
    int fitHeight;
    if (m_pBlankItem != 0) {
        fitHeight = (m_eArrangeMode == 1 ? itemCount : 1) * m_iItemHeight;
        fitWidth = (m_eArrangeMode == 0 ? itemCount : 1) * m_iItemWidth;
    } else {
        int itemWidth = 0;
        int itemHeight = 0;
        TGUIWidget* widget = GetFirstItemWidget();
        widget->SetSizeMode(static_cast<SizeMode>(2), static_cast<SizeMode>(2));
        int i = 0;
        for (Toshi::TNodeList<PGUIItemData>::Iterator it = m_oItemData.Begin(); it != m_oItemData.End(); ++it) {
            if (i >= itemCount) {
                break;
            }
            it->UpdateWidget(widget);
            widget->Layout(-1, -1);
            widget->Pack();
            itemWidth = Max(itemWidth, widget->GetWidth());
            itemHeight = Max(itemHeight, widget->GetHeight());
            i++;
        }
        widget->SetFixedSize(itemWidth, itemHeight);
        if (m_eArrangeMode == 1) {
            fitWidth = itemWidth;
            fitHeight = i * itemHeight;
        } else {
            fitWidth = i * itemWidth;
            fitHeight = itemHeight;
        }
    }
    SetFixedSize(GetWidth() + (fitWidth - width), GetHeight() + (fitHeight - height));
}

static inline PGUIListItem* CastToListItem(Toshi::TGUIWidget* widget)
{
    return widget == 0 || widget->IsA(PGUIListItem::m_sClass) ? static_cast<PGUIListItem*>(widget) : 0;
}

// Shows the items from the first visible one on in the item widgets and hides the widgets that are left over
void PGUIListBox::RefreshItemList()
{
    if (GetStyle() == 0 || m_pListItemStyle == 0) {
        return;
    }
    m_pSelectedWidget = 0;
    if (m_unkD4 == 0) {
        GenerateItemList();
    }
    int index = 0;
    int x;
    int y;
    int width;
    int height;
    GetComponentInteriorBBox(1, x, y, width, height);
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetFirstItemWidget());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widgetEnd(GetChildren().End());
    Toshi::TNodeList<PGUIItemData>::Iterator it = m_pFirstItem;
    if (it.Get() != 0) {
        while (it != m_oItemData.End() && widget != widgetEnd && index < m_iNumVisibleItems) {
            PGUIListItem* item = CastToListItem(widget.Get());
            it->UpdateWidget(item);
            unsigned int state = it->GetState() | STATE_VISIBLE;
            if (!IsState(STATE_ENABLED)) {
                state &= ~STATE_ENABLED;
            }
            item->SetState(static_cast<unsigned int>(~STATE_FOCUSED), state);
            item->Pack();
            item->m_pData = it.Get();
            item->m_iIndex = index;
            if (it == m_pSelectedItem) {
                item->SetFocused(IsFocused());
                m_pSelectedWidget = item;
            } else {
                item->SetFocused(false);
            }
            ++it;
            ++widget;
            index++;
        }
    }
    SetState(STATE_SCROLLABLE_FORWARD, m_iNumVisibleItems > 0 && widget == widgetEnd && it.Get() != 0 && it != m_oItemData.End());
    SetState(STATE_SCROLLABLE_BACKWARD, m_iNumVisibleItems > 0 && m_pFirstItem != 0 && m_pFirstItem->Prev() != 0 && m_pFirstItem->Prev() != m_oItemData.End());
    while (widget != widgetEnd) {
        PGUIListItem* item = CastToListItem(widget.Get());
        item->SetVisible(false);
        item->m_pData = 0;
        item->m_iIndex = -1;
        ++widget;
    }
}

// The keys along the list move by one item; in a grid the keys across it move by a whole row
bool PGUIListBox::DoButtonEvent(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (m_pSelectedWidget != 0 && m_pSelectedItem != 0) {
        if (m_eArrangeMode == 2) {
            if (m_pSelectedWidget == 0 || m_pSelectedItem == 0) {
                return false;
            }
            int index = m_pSelectedWidget->m_iIndex;
            int position = index - m_iFirstItemWidget;
            if (doodad & 0x400) {
                if ((position + 1) % m_iColumnCount == 0) {
                    return false;
                }
                return Navigate(event, 1);
            }
            if (doodad & 0x1000) {
                if (position % m_iColumnCount == 0) {
                    return false;
                }
                return Navigate(event, -1);
            }
            if (doodad & 0x200) {
                if (position < m_iColumnCount) {
                    return false;
                }
                return Navigate(event, -m_iColumnCount);
            }
            if (doodad & 0x800) {
                if (index >= m_oItemData.Count() - m_iColumnCount) {
                    return false;
                }
                return Navigate(event, m_iColumnCount);
            }
            return false;
        }
        if ((m_eArrangeMode == 1 && (doodad & 0x200)) || (m_eArrangeMode == 0 && (doodad & 0x1000))) {
            return Navigate(event, -1);
        }
        if ((m_eArrangeMode == 1 && (doodad & 0x800)) || (m_eArrangeMode == 0 && (doodad & 0x400))) {
            return Navigate(event, 1);
        }
        switch (event->GetDoodad()) {
        case 0x30009:
            return Navigate(event, -1);
        case 0x3000A:
            return Navigate(event, 1);
        default:
            return false;
        }
    }
    GetScreen()->GetAudioContext()->PlaySound(
        m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement_fail"))));
    return false;
}
