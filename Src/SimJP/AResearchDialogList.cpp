// AResearchDialog: the list of the items that can be researched.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "TGUITextureSection.h"
#include "PPropertyValue.h"
#include "APlayerInfo.h"
#include "AParkManager.h"
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "ARootStateController.h"
#include "ASoundManager.h"
#include "AStateClasses.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"
#include "TGUIWidget.h"
#include "TNewDelete.h"
#include "TSystem.h"

// An item that was paid for before goes on without another payment.
void AResearchDialog::StartResearch(AResearchItem* item)
{
    AResearchManager* researchManager = AParkManager::GetResearchManager();
    if (!item->m_bPaidFor && !AParkManager::GetPlayerInfo()->CanCost(item->m_iPriceCost, static_cast<APlayerInfo::MoneyType>(7)))
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x101E), true,
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           false, 60.0f);
        ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(popup);
        return;
    }
    researchManager->StartResearch(item);
    UpdateAvailableList(m_eCategory);
    ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(2), static_cast<ASoundManager::VOICETYPE>(6));
}

PGUIItemData* AResearchDialog::MakeListItem(AResearchItem* item)
{
    Toshi::TLString name;
    Toshi::TGUITextureSection* icon = item != 0 ? item->m_pIcon : 0;
    if (icon == 0)
    {
        icon = m_pDefaultIcon;
    }
    name = item != 0 ? item->GetScreenName() : Toshi::TLString();
    ListItem* listItem = new ListItem(2, 5, item);
    PPropertyValue* values = listItem->GetParameterValues();
    values[0].SetTLString(name);
    values[1].SetTObject(icon);
    return listItem;
}

// Starts the research of the item; a question comes first when something else is being researched
bool AResearchDialog::OnItemSelect(AResearchDialog* dialog, PGUIListBox* listBox, Toshi::TGUIActionEvent* event)
{
    AResearchManager* researchManager = AParkManager::GetResearchManager();
    ListItem* listItem = static_cast<ListItem*>(dialog->m_pItemList->GetSelectedItem());
    if (!listItem->m_pResearchItem->m_bPaidFor &&
        !AParkManager::GetPlayerInfo()->CanCost(listItem->m_pResearchItem->m_iPriceCost, static_cast<APlayerInfo::MoneyType>(7)))
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x1009), locale->Get(0x101E), true, static_cast<AGUICommands::eSimJPCommandEnum>(3),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else if (researchManager->GetCurrentResearch())
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x101D), true, static_cast<AGUICommands::eSimJPCommandEnum>(0x12),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        dialog->m_pChosenItem = listItem->m_pResearchItem;
        dialog->m_oChangeResearchListener.Connect(&popup->m_oResponseEmitter, dialog, OnChangeResearchResponse, 0);
        ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else
    {
        dialog->StartResearch(listItem->m_pResearchItem);
    }
    return true;
}
