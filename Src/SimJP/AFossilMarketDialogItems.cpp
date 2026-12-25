// AFossilMarketDialog: keeps the list of fossils up to date.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "TGUIScreen.h"

bool AFossilMarketDialog::OnSequencingCompleted(AFossilMarketDialog* dialog, ADNAManager*, ADNAManager::SequencingCompletedEvent*)
{
    dialog->RegenerateInventory();
    dialog->UpdateInfo(dialog->FindDNAItem(dialog->m_pDialog->GetScreen()->GetFocusedWidget()));
    return true;
}

bool AFossilMarketDialog::OnMarketUpdate(AFossilMarketDialog* dialog, ADNAManager*, ADNAManager::MarketUpdateEvent*)
{
    dialog->RegenerateInventory();
    dialog->UpdateInfo(dialog->FindDNAItem(dialog->m_pDialog->GetScreen()->GetFocusedWidget()));
    return true;
}

bool AFossilMarketDialog::OnItemSelect(AFossilMarketDialog*, PGUIListBox* listBox, Toshi::TGUIActionEvent*)
{
    if (listBox->GetSelectedItem())
    {
        AGUISystem::GetGUISystem()->GetInputContext()->PopupContextMenu(listBox);
    }
    return true;
}
