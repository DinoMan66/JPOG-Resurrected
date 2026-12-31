// AUnitMaintenanceState: small functions.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "AGameDialog.h"
#include "ADialogClasses.h"
#include "AUnitDialog.h"
#include "AVisComponent.h"
#include "AUnit.h"
#include "AActiveUnit.h"
#include "ACommonBuildingComponent.h"
#include "ALocale.h"
#include "AMessagePopupState.h"
#include "AParkManager.h"
#include "AUnitBuilding.h"
#include "AUnitSelection.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

void AUnitMaintenanceState::OnRemoval()
{
    AGUISystem::GetGUISystem()->DeactivateDialog(m_pDialog);
    AFollowState::OnRemoval();
}

void AUnitMaintenanceState::OnInsertion()
{
    AFollowState::OnInsertion();
    int command = m_pDialog->GetClass().IsA(AUnitCleanPopup::m_sClass) ? 0x49 : 0;
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4414B));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), static_cast<AGUICommands::eSimJPCommandEnum>(command), static_cast<AGUICommands::eSimJPCommandEnum>(0x8B), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    guiSystem->ActivateDialog(m_pDialog, static_cast<AGUISystem::DialogLocation>(4));
}

// The popup for repairs and cleaning, attached to the building
AUnitMaintenanceState::AUnitMaintenanceState(Toshi::TManagedPtr<AUnitProxy> unit)
    : AFollowState(unit)
{
    static_cast<const AVisibleUnit*>(unit->GetUnit())->GetComponent(AVisComponent::m_sClass);
    AGameDialog* dialog = AGUISystem::GetGUISystem()->GetCachedGameDialog(&AUnitRepairPopup::m_sClass);
    if (dialog && !dialog->IsA(AUnitDialog::m_sClass))
    {
        dialog = 0;
    }
    m_pDialog = dialog;
    static_cast<AUnitDialog*>(dialog)->AttachUnit(unit);
}

bool AUnitMaintenanceState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command == 0x49)
    {
        static_cast<AUnitBuilding*>(AParkManager::GetUnitSelection()->GetSelectedUnit())->GetCommonBuildingComponent()->SetCleanNowRequest(true);
        return true;
    }
    else if (command == 0x8B)
    {
        AParkManager::GetUnitSelection()->GetSelectedUnit()->HealUnit(50.0f, static_cast<AUnit::UnitHealType>(1), 0);
        return true;
    }
    else if (command == 0x8A)
    {
        AUnit* unit = AParkManager::GetUnitSelection()->GetSelectedUnit();
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x1009), ALocale::FormatTags(0x1402, unit->GetScreenName(), 2000), false,
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        m_oDemolishListener.Connect(&popup->m_oResponseEmitter, this, OnDemolishResponse, 0);
        TransferControl(popup);
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
