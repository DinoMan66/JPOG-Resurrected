// AUnitMaintenanceState: small functions.
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "AGameDialog.h"
#include "ADialogClasses.h"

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
