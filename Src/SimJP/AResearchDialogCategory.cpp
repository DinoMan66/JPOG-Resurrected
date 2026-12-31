// AResearchDialog: choosing a category and showing its items.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "ARootStateController.h"
#include "PGUIDialog.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"
#include "TGUIActionEvent.h"
#include "TGUIRolloverEvent.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"

bool AResearchDialog::OnActivate()
{
    bool result = AFullScreenDialog::OnActivate();
    AResearchManager* researchManager = AParkManager::GetResearchManager();
    m_oFocusListener.Connect(GetGUIDialog()->GetScreen()->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    m_oCompletionListener.Connect(&researchManager->m_oCompletionEmitter, this, OnResearchCompleted, 0);
    m_oNewResearchListener.Connect(&researchManager->m_oNewResearchEmitter, this, OnNewResearchAvailable, 0);
    m_eCategory = FindResearchCategory(GetGUIDialog()->GetScreen()->GetFocusedWidget());
    UpdateInfo(m_eCategory);
    UpdateAvailableList(m_eCategory);
    GetGUIDialog()->Layout(-1, -1);
    GetGUIDialog()->Pack();
    m_pItemList->SizeToFit(3, 2);
    GetGUIDialog()->Layout(-1, -1);
    GetGUIDialog()->Pack();
    AParkEventSystem::GetParkEventSystem()->AddEvent(0x8F, false, 0, 0.0f);
    return result;
}

bool AResearchDialog::OnDeactivate()
{
    m_oFocusListener.Disconnect();
    m_oCompletionListener.Disconnect();
    m_oNewResearchListener.Disconnect();
    m_pItemList->RemoveAllItems();
    return AFullScreenDialog::OnDeactivate();
}

bool AResearchDialog::OnFocusChange(AResearchDialog* dialog, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    Toshi::TGUIWidget* widget = event->m_pWidget;
    if (widget != dialog->m_pItemList)
    {
        if (widget->IsDescendantOf(dialog->GetGUIDialog()))
        {
            if (event->m_unk00 == dialog->m_pItemList)
            {
                ARootStateController::GetRootStateController()->GetCurrentHUDState().SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(0),
                                                                                                   static_cast<AGUICommands::eSimJPCommandEnum>(6));
                dialog->m_bListFocused = false;
            }
            AResearchManager::Category category = dialog->FindResearchCategory(widget);
            if (category != 0)
            {
                dialog->UpdateAvailableList(category);
                dialog->UpdateInfo(category);
            }
            else
            {
                dialog->UpdateAvailableList(static_cast<AResearchManager::Category>(0));
                dialog->UpdateInfo(static_cast<AResearchItem*>(0));
            }
            PGUIListBox* list = dialog->m_pItemList;
            list->SelectItem(0);
            list->RefreshItemList();
        }
    }
    else
    {
        // from the list, the category that it was entered from is to the left
        if (dialog->FindResearchCategory(event->m_unk00) != 0)
        {
            dialog->GetGUIDialog()->SetFocusNeighbour(dialog->m_pItemList, static_cast<Toshi::TGUIWidget::NeighbourDirection>(3), event->m_unk00);
        }
        ListItem* item = static_cast<ListItem*>(dialog->m_pItemList->GetSelectedItem());
        if (item != 0)
        {
            dialog->UpdateInfo(item->m_pResearchItem);
        }
    }
    return true;
}

bool AResearchDialog::OnGroupSelect(AResearchDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    if (dialog->m_pItemList->GetItemData()->Count() > 0)
    {
        dialog->m_pItemList->RequestFocus();
        ARootStateController::GetRootStateController()->GetCurrentHUDState().SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(0),
                                                                                           static_cast<AGUICommands::eSimJPCommandEnum>(5));
        dialog->m_bListFocused = true;
    }
    return true;
}

bool AResearchDialog::OnRowChange(AResearchDialog* dialog, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event)
{
    ListItem* item = static_cast<ListItem*>(list->GetSelectedItem());
    AResearchItem* researchItem = item == 0 ? 0 : item->m_pResearchItem;
    dialog->UpdateInfo(researchItem);
    return true;
}
