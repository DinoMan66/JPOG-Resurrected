// PGUITableBox: the size of its parts, the rows and the choice of one of them.
#define PGUICORE_EXPORTS
#include "PGUITableBox.h"
#include "PGUIRowChangeEvent.h"
#include "PGUIRowData.h"
#include "PPropertyValue.h"
#include "TGUIComponentCache.h"
#include "TGUIComponentInfo.h"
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

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

void PGUITableBox::Pack()
{
    if (GetStyle() != 0) {
        int backWidth = 0;
        int backHeight = 0;
        int forwardWidth = 0;
        int forwardHeight = 0;
        GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), backWidth, backHeight);
        GetStyle()->GetComponentPreferredSize(3, GetParameterValues(), forwardWidth, forwardHeight);
        SetComponentBBox(0, 0, 0, GetWidth(), GetHeight());
        int x;
        int y;
        int width;
        int height;
        if (m_iOrientation == 0) {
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
    }
    PGUIPanel::Pack();
    UpdateWidgetWidths();
    RefreshItemList();
    SetValidated(true);
}

void PGUITableBox::Layout(short width, short height)
{
    SetLayoutValid(true);
    PGUIPanel::Layout(width, height);
    if (GetSizeModeHoriz() == 0 && GetSizeModeVert() == 0) {
        return;
    }
    int layoutWidth = GetWidth();
    int layoutHeight = GetHeight();
    if (GetStyle() != 0) {
        int componentWidth = 0;
        int componentHeight = 0;
        if (GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), componentWidth, componentHeight)) {
            if (m_iOrientation == 0) {
                layoutWidth += componentWidth;
                layoutHeight = Max(layoutHeight, componentHeight);
            } else {
                layoutWidth = Max(layoutWidth, componentWidth);
                layoutHeight += componentHeight;
            }
        }
        if (GetStyle()->GetComponentPreferredSize(3, GetParameterValues(), componentWidth, componentHeight)) {
            if (m_iOrientation == 0) {
                layoutWidth += componentWidth;
                layoutHeight = Max(layoutHeight, componentHeight);
            } else {
                layoutWidth = Max(layoutWidth, componentWidth);
                layoutHeight += componentHeight;
            }
        }
    }
    if (GetSizeModeHoriz() != 0) {
        SetWidth(layoutWidth);
    }
    if (GetSizeModeVert() != 0) {
        SetHeight(layoutHeight);
    }
}

// The stamp widgets go back into the table without the values of the last row that they drew
void PGUITableBox::Flush()
{
    if (m_ppStampWidgets != 0) {
        for (int i = 0; i < m_iColumnCount; i++) {
            TGUIWidget* widget = m_ppStampWidgets[i];
            Toshi::TGUIStyle* style = widget->GetStyle();
            if (style != 0) {
                for (int j = 0; j < style->GetParameterCount(); j++) {
                    widget->SetParameter(j, PPropertyValue());
                }
            }
            widget->InvalidateComponentCache(false);
        }
        InsertStampWidgets();
        tfree(m_ppStampWidgets);
        tfree(m_piColumnWidths);
        m_ppStampWidgets = 0;
        m_piColumnWidths = 0;
    }
    m_oRowBBoxes.Clear();
}

void PGUITableBox::SelectItemAtPoint(int x, int y)
{
    PGUIRowData* selected = 0;
    Toshi::TNodeList<PGUIRowData>::Iterator it = m_pFirstRow;
    for (int i = 0; i < m_iNumVisibleRows; i++) {
        if (m_oRowBBoxes[i].Contains(x, y)) {
            selected = it.Get();
            break;
        }
        ++it;
    }
    SelectItemImpl(selected);
    RefreshItemList();
}

bool PGUITableBox::FindItemAtPoint(int x, int y, PGUIRowData*& row, int& column)
{
    Toshi::TNodeList<PGUIRowData>::Iterator it = m_pFirstRow;
    for (int i = 0; i < m_iNumVisibleRows; i++) {
        if (m_oRowBBoxes[i].Contains(x, y)) {
            int interiorX;
            int interiorY;
            int interiorWidth;
            int interiorHeight;
            GetComponentInteriorBBox(1, interiorX, interiorY, interiorWidth, interiorHeight);
            x -= interiorX;
            for (int j = 0; j < m_iColumnCount; j++) {
                x -= m_piColumnWidths[j];
                if (x < 0) {
                    row = it.Get();
                    column = j;
                    return true;
                }
            }
            return false;
        }
        ++it;
    }
    return false;
}

// The height of the row
int PGUITableBox::UpdateWidgets(PGUIRowData* row)
{
    int rowHeight = 0;
    for (int i = 0; i < m_iColumnCount; i++) {
        TGUIWidget* widget = m_ppStampWidgets[i];
        Toshi::TGUIStyle* style = widget->GetStyle();
        if (style != 0) {
            PPropertyValue* values = row->m_ppParameterValues[i];
            for (int j = 0; j < style->GetParameterCount(); j++) {
                widget->SetParameter(j, values[j]);
            }
        }
        widget->SetState(static_cast<unsigned int>(~(STATE_ENABLED | STATE_FOCUSED | STATE_VISIBLE)), row->m_puStates[i]);
        widget->SetFixedWidth(m_piColumnWidths[i]);
        widget->SetVisible(true);
        widget->Layout(-1, -1);
        widget->Pack();
        rowHeight = Max(rowHeight, widget->GetHeight());
    }
    return rowHeight;
}

// The row next to the removed one takes its place as the selected row and as the first one
void PGUITableBox::RemoveItemImpl(PGUIRowData* row)
{
    if (m_pSelectedRow == row) {
        if (m_pSelectedRow->Next() != m_oRows.End()) {
            SelectItemImpl(m_pSelectedRow->Next());
        } else if (m_pSelectedRow->Prev() != m_oRows.End()) {
            SelectItemImpl(m_pSelectedRow->Prev());
        } else {
            SelectItemImpl(0);
        }
    }
    if (!IsState(STATE_SCROLLABLE_FORWARD) && IsState(STATE_SCROLLABLE_BACKWARD) == true && m_pFirstRow != row) {
        m_pFirstRow = m_pFirstRow->Prev();
    } else if (m_pFirstRow == row) {
        if (m_pFirstRow->Next() != m_oRows.End()) {
            m_pFirstRow = m_pFirstRow->Next();
        } else if (m_pFirstRow->Prev() != m_oRows.End()) {
            m_pFirstRow = m_pFirstRow->Prev();
        } else {
            m_pFirstRow = 0;
        }
    }
    m_oRows.Remove(row);
    delete row;
}

void PGUITableBox::SelectItemImpl(PGUIRowData* row)
{
    if (m_pSelectedRow != row) {
        if (row == m_oRows.End()) {
            row = 0;
        }
        if (m_pSelectedRow != 0) {
            m_pSelectedRow->RemoveState(0x10);
        }
        m_pSelectedRow = row;
        if (row != 0) {
            row->AddState(0x10);
            EnsureVisibleImpl(m_pSelectedRow);
        }
        for (Toshi::TGUIWidgetAction* action = GetActionList().Head(); action != GetActionList().End(); action = action->Next()) {
            action->SetEnabled(m_pSelectedRow != 0);
        }
        Toshi::PGUIRowChangeEvent event;
        event.m_pRow = m_pSelectedRow;
        m_oRowChangeEmitter.Throw(&event);
        Toshi::TGUIScreen* screen = GetScreen();
        if (screen != 0) {
            screen->GetInputContext()->UpdateStatusDisplay();
        }
    }
}
