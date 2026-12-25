// AFossilMarketDialog: the items for sale.
#include "ADialogClasses.h"
#include "ADNAItem.h"
#include "ADinopediaState.h"
#include "ADinopediaSpeciesDialog.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool AFossilMarketDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x8D:
        OnBuyItem(widget);
        return true;
    case 0x3D:
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(
            new ADinopediaState(&ADinopediaSpeciesDialog::m_sClass, m_pItemType->GetParameter(0).GetTLString()));
        return true;
    default:
        return AGameDialog::ProcessCommand(command, widget);
    }
}

void AFossilMarketDialog::RegenerateInventory()
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    int selectedUID = m_iSelectedUID;
    m_pMarketItems->RemoveAllItems();
    ItemListData* selected = 0;
    Toshi::TNodeList<ADNAItem>& items = manager->GetMarketItems();
    Toshi::TNodeList<ADNAItem>::Iterator it = items.Begin();
    bool empty = it == items.End();
    if (empty)
    {
        m_pMarketItems->SetVisible(false);
        m_unk6C->SetVisible(true);
    }
    else
    {
        m_pMarketItems->SetVisible(true);
        m_unk6C->SetVisible(false);
    }
    while (it != items.End())
    {
        ItemListData* data = MakeListItem(it.Get());
        m_pMarketItems->AddItem(data);
        if (selectedUID == it->GetUID())
        {
            selected = data;
        }
        ++it;
    }
    m_pMarketItems->RefreshItemList();
    if (selected)
    {
        PGUIListBox* listBox = m_pMarketItems;
        listBox->SelectItem(selected);
        listBox->RefreshItemList();
    }
    else
    {
        m_iSelectedUID = -1;
    }
}

bool AFossilMarketDialog::OnItemChange(AFossilMarketDialog* dialog, PGUIListBox* listBox, Toshi::PGUIItemChangeEvent* event)
{
    ItemListData* data = static_cast<ItemListData*>(listBox->GetSelectedItem());
    if (data)
    {
        dialog->m_iSelectedUID = data->m_pItem->GetUID();
        dialog->UpdateInfo(data->m_pItem);
    }
    else
    {
        dialog->m_iSelectedUID = -1;
        dialog->UpdateInfo(0);
    }
    return true;
}

bool AFossilMarketDialog::OnBuyItemConfirm(AFossilMarketDialog* dialog, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    if (event->m_eCommand == 0x12)
    {
        ADNAItem* item = dialog->m_pBuyItem;
        // The neighbour in the list is selected afterwards
        Toshi::TNodeList<ADNAItem>* items = item->GetList();
        ADNAItem* next = item->Next();
        if (next && next != items->End())
        {
            dialog->m_iSelectedUID = next->GetUID();
        }
        else
        {
            ADNAItem* previous = item->Prev();
            if (previous && previous != items->End())
            {
                dialog->m_iSelectedUID = previous->GetUID();
            }
        }
        manager->Purchase(item);
        dialog->RegenerateInventory();
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(0), static_cast<ASoundManager::VOICETYPE>(6));
    }
    popup->RemoveSelf();
    return true;
}

ADNAItem* AFossilMarketDialog::FindDNAItem(Toshi::TGUIWidget* widget)
{
    if (widget == m_pMarketItems)
    {
        ItemListData* data = static_cast<ItemListData*>(m_pMarketItems->GetSelectedItem());
        if (data)
        {
            return data->m_pItem;
        }
    }
    return 0;
}
