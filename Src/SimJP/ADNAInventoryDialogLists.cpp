// ADNAInventoryDialog: the stored items and the queue.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADNAItem.h"
#include "ADinoConstants.h"
#include "ADinoList.h"
#include "ADinopediaState.h"
#include "ADinopediaSpeciesDialog.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "AInputMap.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TGUIScreen.h"
#include "TGUIWidgetInputEvent.h"
#include "TGUIWindow.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool ADNAInventoryDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x64:
        OnSellItem(widget);
        return true;
    case 0x67:
        OnRemoveItem(widget);
        return true;
    case 0x66:
        OnSequenceItem(widget);
        return true;
    case 0x3D:
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(
            new ADinopediaState(&ADinopediaSpeciesDialog::m_sClass, m_pItemType->GetParameter(0).GetTLString()));
        return true;
    case 0x65:
        OnMoveUpItem(widget);
        return true;
    }
    return AGameDialog::ProcessCommand(command, widget);
}

void ADNAInventoryDialog::UpdateAll()
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    if (!manager->GetItemsStored().IsEmpty())
    {
        m_pStoredItems->SetVisible(true);
        m_unk6C->SetVisible(false);
    }
    RegenerateQueue();
    RegenerateInventory();
    UpdateCurrentItem();
    if (manager->GetItemsStored().IsEmpty())
    {
        m_pStoredItems->SetVisible(false);
        m_unk6C->SetVisible(true);
    }
    if (manager->GetItemsStored().IsEmpty())
    {
        if (manager->GetSequenceItem())
        {
            m_pCurrentItemIcon->SetVisible(true);
        }
        m_pDialog->SetDefaultFocus(m_pCurrentItemIcon);
    }
    else
    {
        m_pStoredItems->SetVisible(true);
        m_pDialog->SetDefaultFocus(m_pStoredItems);
    }
    UpdateInfo(FindDNAItem(m_pDialog->GetScreen()->GetFocusedWidget()));
}

void ADNAInventoryDialog::RegenerateQueue()
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    Toshi::TNodeList<ADNAItem>& queued = manager->GetItemsQueued();
    Toshi::TNodeList<ADNAItem>::Iterator it = queued.Begin();
    AGUISystem::GetGUISystem();
    int i = 0;
    while (it != queued.End())
    {
        Toshi::TGUIWidget* icon = m_ppQueueIcons[i];
        icon->SetVisible(true);
        icon->SetParameter(0, it->GetIcon());
        ++it;
        i++;
    }
    for (; i < NUM_QUEUE_ITEMS; i++)
    {
        m_ppQueueIcons[i]->SetVisible(false);
    }
}

void ADNAInventoryDialog::RegenerateInventory()
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    int selectedUID = m_iSelectedUID;
    m_pStoredItems->RemoveAllItems();
    ItemListData* selected = 0;
    Toshi::TNodeList<ADNAItem>& stored = manager->GetItemsStored();
    for (Toshi::TNodeList<ADNAItem>::Iterator it = stored.Begin(); it != stored.End(); ++it)
    {
        ItemListData* data = MakeListItem(it.Get());
        m_pStoredItems->AddItem(data);
        if (selectedUID == it->GetUID())
        {
            selected = data;
        }
    }
    m_pStoredItems->RefreshItemList();
    if (selected)
    {
        PGUIListBox* listBox = m_pStoredItems;
        listBox->SelectItem(selected);
        listBox->RefreshItemList();
    }
    else
    {
        m_iSelectedUID = -1;
    }
}

void ADNAInventoryDialog::UpdateCurrentItem()
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    ADNAItem* item = manager->GetSequenceItem();
    if (item)
    {
        int dinoIndex = item->GetDinoIndex();
        if (item->GetType() == 0)
        {
            m_pCurrentItemName->SetParameter(0, manager->GetDinoList()->GetDinoInfo(dinoIndex)->GetScreenName());
        }
        else
        {
            m_pCurrentItemName->SetParameter(0, ADinoConstants::GetItemTypeName(item->GetType()));
        }
        m_pCurrentItemIcon->SetParameter(0, item->GetIcon());
        m_pCurrentItemName->SetVisible(true);
    }
    else
    {
        m_pCurrentItemName->SetVisible(false);
    }
    UpdateInfo(FindDNAItem(m_pDialog->GetScreen()->GetFocusedWidget()));
}

bool ADNAInventoryDialog::OnQueueItemInput(ADNAInventoryDialog* dialog, Toshi::TGUIWidget* widget, Toshi::TGUIWidgetInputEvent* event)
{
    if (event->m_pEvent->GetEventType() == 0)
    {
        if (AInputMap::GetInputMap()->IsInput(event->m_pEvent->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0xB)))
        {
            AGUISystem::GetGUISystem()->GetInputContext()->PopupContextMenu(widget);
            event->m_bHandled = true;
        }
    }
    return true;
}

bool ADNAInventoryDialog::OnItemChange(ADNAInventoryDialog* dialog, PGUIListBox* listBox, Toshi::PGUIItemChangeEvent* event)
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
    }
    return true;
}

bool ADNAInventoryDialog::OnRemoveItem(Toshi::TGUIWidget* widget)
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    ADNAItem* item = FindDNAItem(widget);
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (manager->IsStorageFull())
    {
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x1008), true,
            static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else
    {
        manager->AddStoredItem(item);
        UpdateAll();
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(2), static_cast<ASoundManager::VOICETYPE>(6));
    }
    return true;
}

bool ADNAInventoryDialog::OnSellItem(Toshi::TGUIWidget* widget)
{
    ADNAItem* item = FindDNAItem(widget);
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x1003), false,
        static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
        static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    m_pSellItem = item;
    m_oSellConfirmListener.Connect(&popup->m_oResponseEmitter, this, OnSellItemConfirm, 0);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    return true;
}

bool ADNAInventoryDialog::OnMoveUpItem(Toshi::TGUIWidget* widget)
{
    AParkManager::GetDNAManager()->MoveUp(FindDNAItem(widget));
    RegenerateQueue();
    UpdateCurrentItem();
    Toshi::TGUIWidget* neighbour = widget->GetWindow()->GetFocusNeighbour(widget, static_cast<Toshi::TGUIWidget::NeighbourDirection>(1));
    if (neighbour)
    {
        neighbour->RequestFocus();
    }
    UpdateInfo(FindDNAItem(m_pDialog->GetScreen()->GetFocusedWidget()));
    return true;
}

bool ADNAInventoryDialog::OnSellItemConfirm(ADNAInventoryDialog* dialog, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    popup->RemoveSelf();
    if (event->m_eCommand == 0x12)
    {
        ADNAItem* item = dialog->m_pSellItem;
        // The neighbour in the list is selected afterwards
        Toshi::TNodeList<ADNAItem>* items = item->GetList();
        ADNAItem* next = item->Next();
        ADNAItem* previous = item->Prev();
        if (next && next != items->End())
        {
            dialog->m_iSelectedUID = next->GetUID();
        }
        else if (previous && previous != items->End())
        {
            dialog->m_iSelectedUID = previous->GetUID();
        }
        manager->Sell(item);
    }
    dialog->UpdateAll();
    return true;
}

ADNAItem* ADNAInventoryDialog::FindDNAItem(Toshi::TGUIWidget* widget)
{
    ADNAManager* manager = AParkManager::GetDNAManager();
    if (widget == m_pStoredItems)
    {
        ItemListData* data = static_cast<ItemListData*>(m_pStoredItems->GetSelectedItem());
        if (data)
        {
            return data->m_pItem;
        }
        return 0;
    }
    if (widget == m_pCurrentItemIcon)
    {
        return manager->GetSequenceItem();
    }
    Toshi::TNodeList<ADNAItem>& queued = manager->GetItemsQueued();
    Toshi::TNodeList<ADNAItem>::Iterator it = queued.Begin();
    int i = 0;
    for (; it != queued.End() && i < NUM_QUEUE_ITEMS; ++it)
    {
        if (widget == m_ppQueueIcons[i])
        {
            return it.Get();
        }
        i++;
    }
    return 0;
}
