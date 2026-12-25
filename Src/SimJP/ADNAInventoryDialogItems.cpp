// ADNAInventoryDialog: the item under the pointer or with the focus.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIListBox.h"
#include "TGUIRolloverEvent.h"

bool ADNAInventoryDialog::OnRollover(ADNAInventoryDialog* dialog, Toshi::TGUIScreen*, Toshi::TGUIRolloverEvent* event)
{
    ADNAItem* item = dialog->FindDNAItem(event->m_pWidget);
    dialog->m_unkC8 = item != 0;
    dialog->UpdateInfo(item);
    return true;
}

bool ADNAInventoryDialog::OnFocusChange(ADNAInventoryDialog* dialog, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent* event)
{
    ADNAItem* item = dialog->FindDNAItem(event->m_pWidget);
    dialog->m_unkC8 = item != 0;
    dialog->UpdateInfo(item);
    return true;
}

bool ADNAInventoryDialog::OnItemSelect(ADNAInventoryDialog*, PGUIListBox* listBox, Toshi::TGUIActionEvent*)
{
    if (listBox->GetSelectedItem())
    {
        AGUISystem::GetGUISystem()->GetInputContext()->PopupContextMenu(listBox);
    }
    return true;
}
