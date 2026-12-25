// ADNAInventoryDialog: new items change the list.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"

bool ADNAInventoryDialog::OnNewAcqusitions(ADNAInventoryDialog* dialog, ADNAManager*, ADNAManager::AcquisitionEvent*)
{
    dialog->UpdateAll();
    if (!dialog->m_unkC8)
    {
        dialog->m_pDialog->RequestFocus();
    }
    return true;
}
