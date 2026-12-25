// AResearchDialog: the research of a category.
#include "ADialogClasses.h"
#include "AParkManager.h"
#include "AResearchManager.h"
#include "TGUIWidget.h"
#include "PGUIListBox.h"
#include "PGUIItemData.h"
#include "TGUIValueChangeEvent.h"

bool AResearchDialog::OnChangeResearchResponse(AResearchDialog* dialog, AMessagePopupState*, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        dialog->StartResearch(dialog->m_pChosenItem);
    }
    return false;
}

bool AResearchDialog::OnNewResearchAvailable(AResearchDialog* dialog, AResearchManager*, AResearchManager::NewResearchAvailableEvent*)
{
    dialog->UpdateAvailableList(dialog->m_eCategory);
    return true;
}

bool AResearchDialog::OnTeamSizeChange(AResearchDialog*, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AResearchManager* research = AParkManager::GetResearchManager();
    research->SetTeamSize(event->m_oValue.GetInteger());
    return true;
}

bool AResearchDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    return AGameDialog::ProcessCommand(command, widget);
}

void AResearchDialog::GotoCategory(AResearchManager::Category category)
{
    m_apCategoryWidgets[category]->RequestFocus();
}

void AResearchDialog::UpdateInfo(AResearchManager::Category category)
{
    AResearchManager* research = AParkManager::GetResearchManager();
    m_pItemInfo->SetVisible(false);
    m_pCategoryHelp->SetParameter(0, research->GetCategoryHelp(category));
    m_pCategoryHelp->SetVisible(true);
}
