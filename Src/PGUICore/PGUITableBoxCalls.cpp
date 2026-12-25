// PGUITableBox: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PGUICORE_EXPORTS
#include "PGUITableBox.h"
#include "TMemory.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"



PGUITableBox::~PGUITableBox()
{
    m_oRows.RemoveAll();
}

// Scrolls the table so that the row is visible: a row above the first one becomes the first row, a row below
// the visible ones becomes the last visible row
void PGUITableBox::EnsureVisibleImpl(PGUIRowData* row)
{
    if (IsItemVisible(row)) {
        return;
    }
    Toshi::TNodeList<PGUIRowData>::Iterator it(row);
    Toshi::TNodeList<PGUIRowData>::Iterator end(m_oRows.End());
    for (; end != it; ++it) {
        if (it.Get() == m_pFirstRow) {
            m_pFirstRow = row;
            return;
        }
    }
    m_pFirstRow = row;
    for (int i = 0; i < m_iNumVisibleRows - 1; i++) {
        m_pFirstRow = m_pFirstRow->Prev();
    }
}
