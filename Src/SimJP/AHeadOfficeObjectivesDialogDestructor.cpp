// AHeadOfficeObjectivesDialog: empties its table.
#include "ADialogClasses.h"
#include "PGUITableBox.h"

AHeadOfficeObjectivesDialog::~AHeadOfficeObjectivesDialog()
{
    m_pTable->Flush();
    m_pTable->RemoveAllItems();
}
