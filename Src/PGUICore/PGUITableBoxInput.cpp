// PGUITableBox: draws the rows with the stamp widgets, and what the buttons and the pointer do.
#define PGUICORE_EXPORTS
#include "PGUITableBox.h"
#include "PGUIRowData.h"
#include "PGUIRowSelectEvent.h"
#include "PPropertyName.h"
#include "TGUIComponentCache.h"
#include "TGUIDisplayContext.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Takes the widgets below the header row out of the table; without such a row the stamp widgets are copies of the header
void PGUITableBox::RemoveStampWidgets()
{
    if (m_ppStampWidgets != 0) {
        Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetChildren().Begin());
        if (m_iColumnCount < GetChildren().Count()) {
            int i;
            for (i = 0; i < m_iColumnCount; i++, ++widget) {
                m_piColumnWidths[i] = widget->GetWidth();
            }
            --widget;
            for (i = 0; i < m_iColumnCount; i++) {
                TGUIWidget* stamp = widget->Next();
                RemoveWidget(stamp);
                m_ppStampWidgets[i] = stamp;
            }
        } else {
            for (int i = 0; i < m_iColumnCount; i++, ++widget) {
                m_ppStampWidgets[i] = widget->Clone();
                widget->SetFixedHeight(1);
                widget->SetVisible(false);
            }
        }
    }
}

// Every visible row is drawn by the same widgets
bool PGUITableBox::OnPaint(Toshi::TGUIDisplayContext* context)
{
    bool painted = TGUIWidget::OnPaint(context);
    if (m_ppStampWidgets == 0 || m_oRows.IsEmpty()) {
        return painted;
    }
    if (m_pFirstRow != 0) {
        int interiorX;
        int interiorY;
        int interiorWidth;
        int interiorHeight;
        GetComponentInteriorBBox(1, interiorX, interiorY, interiorWidth, interiorHeight);
        int left = GetStyle() != 0 ? GetStyle()->GetMarginLeft() : 0;
        Toshi::TNodeList<PGUIRowData>::Iterator row = m_pFirstRow;
        int y = GetChildren().Head()->GetHeight() + GetChildren().Head()->GetYPos();
        for (int i = 0; i < m_iNumVisibleRows; i++) {
            int rowHeight = UpdateWidgets(row.Get());
            int x = left;
            for (int j = 0; j < m_iColumnCount; j++) {
                TGUIWidget* widget = m_ppStampWidgets[j];
                unsigned int state = row->m_puStates[j];
                if (row == m_pSelectedRow) {
                    state |= (IsFocused() ? STATE_FOCUSED : 0) | STATE_SELECTED;
                }
                if (!IsEnabled()) {
                    state &= ~STATE_ENABLED;
                }
                widget->SetPosition(x, y);
                widget->SetState(static_cast<unsigned int>(STATE_ENABLED | STATE_FOCUSED | STATE_VISIBLE | STATE_SELECTED), state);
                context->PushClip(widget->GetXPos(), widget->GetYPos(), widget->GetWidth(), widget->GetHeight());
                widget->OnPaint(context);
                context->PopClip();
                x += widget->GetWidth();
            }
            y += rowHeight;
            ++row;
        }
    }
    return painted;
}

// Button 1 chooses the selected row when the selection mode allows it for such a row
bool PGUITableBox::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonPress(event, doodad) == true) {
        return true;
    }
    if (DoButtonEvent(event, doodad)) {
        return true;
    }
    if (doodad & 1) {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        if (m_pSelectedRow != 0) {
            int enabled = m_pSelectedRow->m_puStates[0] & 1;
            if ((enabled && (m_eSelectionMode & 1)) || (!enabled && (m_eSelectionMode & 2))) {
                GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                    PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"select")))));
                Toshi::PGUIRowSelectEvent selection;
                selection.m_pRow = m_pSelectedRow;
                selection.m_iColumn = -1;
                selection.m_unk08 = 2;
                m_oRowSelectEmitter.Throw(&selection);
            }
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"select_fail")))));
        }
        return true;
    }
    return false;
}

// Parts 2 and 3 are the arrows, part 1 holds the rows
bool PGUITableBox::DoButtonEvent(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if ((m_iOrientation == 1 && (doodad & 0x200)) || (m_iOrientation == 0 && (doodad & 0x1000))) {
        return Navigate(event, -1);
    }
    if ((m_iOrientation == 1 && (doodad & 0x800)) || (m_iOrientation == 0 && (doodad & 0x400))) {
        return Navigate(event, 1);
    }
    switch (event->GetDoodad()) {
    case 0x30009:
        return Navigate(event, -1);
    case 0x3000A:
        return Navigate(event, 1);
    }
    if (doodad & 0x4000) {
        int x;
        int y;
        Toshi::TGUIScreen* screen = GetScreen();
        TransformDeviceToWidget(screen->GetPointerPositionX(), screen->GetPointerPositionY(), x, y);
        if (GetComponentBBox(2).Contains(x, y)) {
            Navigate(event, -1);
        } else if (GetComponentBBox(3).Contains(x, y)) {
            Navigate(event, 1);
        } else if (GetComponentBBox(1).Contains(x, y)) {
            PGUIRowData* row;
            int column;
            if (FindItemAtPoint(x, y, row, column)) {
                SelectItemImpl(row);
                RefreshItemList();
                GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                    PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"select")))));
                Toshi::PGUIRowSelectEvent selection;
                selection.m_pRow = row;
                selection.m_iColumn = column;
                selection.m_unk08 = 0;
                m_oRowSelectEmitter.Throw(&selection);
            }
        }
        return true;
    }
    return false;
}

// Finds the rows that fit below the header and where they are. State 0x40 tells the style that there are rows
// above the first visible one, state 0x80 that there are rows below the last one.
void PGUITableBox::RefreshItemList()
{
    m_iNumVisibleRows = 0;
    if (m_oRows.IsEmpty() || m_pFirstRow == 0) {
        SetState(0x40, false);
        SetState(0x80, false);
        return;
    }
    int left;
    int top;
    int width;
    int height;
    GetComponentInteriorBBox(1, left, top, width, height);
    int y = GetChildren().Head()->GetYPos() + GetChildren().Head()->GetHeight();
    int count = 0;
    Toshi::TNodeList<PGUIRowData>::Iterator row(m_pFirstRow);
    while (row != m_oRows.End()) {
        int rowHeight = UpdateWidgets(row.Get());
        if (y + rowHeight > height) {
            break;
        }
        m_oRowBBoxes.SetCount(count + 1);
        m_oRowBBoxes[count] = Toshi::TGUIRectangle(left, y, width, rowHeight);
        m_unkC4 = row.Get();
        count++;
        y += rowHeight;
        ++row;
    }
    m_iNumVisibleRows = count;
    bool rowsBelow = row != m_oRows.End();
    SetState(0x40, m_pFirstRow != m_oRows.Head());
    SetState(0x80, rowsBelow);
}
