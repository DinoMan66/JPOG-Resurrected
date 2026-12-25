// AWindowsControlsOptionsDialog: the table of the actions and the controls assigned to them.
#include "ADialogClasses.h"
#include "PGUITableBox.h"
#include "PGUIRowSelectEvent.h"

AWindowsControlsOptionsDialog::RowData* AWindowsControlsOptionsDialog::FindControl(int control)
{
    Toshi::TNodeList<PGUIRowData>* rows = m_pTable->GetItemData();
    for (Toshi::TNodeList<PGUIRowData>::Iterator it = rows->Begin(); it != rows->End(); ++it)
    {
        RowData* row = static_cast<RowData*>(it.Get());
        if (control == row->m_aiControls[0] || control == row->m_aiControls[1])
        {
            return row;
        }
    }
    return 0;
}

void AWindowsControlsOptionsDialog::RemoveControl(int control)
{
    Toshi::TNodeList<PGUIRowData>* rows = m_pTable->GetItemData();
    for (Toshi::TNodeList<PGUIRowData>::Iterator it = rows->Begin(); it != rows->End(); ++it)
    {
        RowData* row = static_cast<RowData*>(it.Get());
        for (int i = 0; i < 2; i++)
        {
            if (control == row->m_aiControls[i])
            {
                row->f57df60(i, 0);
            }
        }
    }
}

bool AWindowsControlsOptionsDialog::OnDeactivate()
{
    m_pTable->RemoveAllItems();
    if (m_bSelecting)
    {
        static_cast<RowData*>(m_pTable->GetSelectedItem())->f57e180(m_iSelectedColumn, false);
        m_bSelecting = false;
    }
    return AGameDialog::OnDeactivate();
}

// A double click takes the first free column, or else the first one
bool AWindowsControlsOptionsDialog::OnRowSelect(AWindowsControlsOptionsDialog* dialog, PGUITableBox* table, Toshi::PGUIRowSelectEvent* event)
{
    RowData* row = static_cast<RowData*>(event->m_pRow);
    if (row != 0)
    {
        int column = 1;
        if (event->m_unk08 == 2)
        {
            for (int i = 0; i < 2; i++)
            {
                if (row->m_aiControls[i] == 0)
                {
                    column = i + 1;
                    break;
                }
            }
        }
        else if (event->m_unk08 == 0)
        {
            column = event->m_iColumn;
        }
        else
        {
            return true;
        }
        if (column > 0)
        {
            dialog->m_bSelecting = true;
            dialog->m_iSelectedColumn = column - 1;
            row->f57e180(column - 1, true);
        }
    }
    return true;
}
