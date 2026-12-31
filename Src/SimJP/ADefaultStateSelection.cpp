// ADefaultState: the unit under the pointer and the unit the player has selected.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADefaultState.h"
#include "AUnitSelection.h"
#include "AApplication.h"
#include "ACameraManager.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ATarget.h"
#include "AUnit.h"
#include "AUnitBuilding.h"
#include "AUnitSelectionHudElement.h"

extern AApplication g_oTheApp;

void ADefaultState::UpdateSelectedUnit()
{
    if (AParkEventSystem::GetParkEventSystem()->IsFolderSetEmpty())
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(1), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
    else
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(1), static_cast<AGUICommands::eSimJPCommandEnum>(8));
    }
    ATarget* target = g_oTheApp.GetRootTask()->GetGameController()->GetTarget();
    AUnitSelection* unitSelection = AParkManager::GetUnitSelection();
    AUnit* targetedUnit = target->GetTargettedUnit(0, 0, 0);
    AUnit* selectedUnit = unitSelection->GetSelectedUnit();
    AGUISystem::GetGUISystem();
    // A building does not stay selected (a wall does), and neither does a unit that dies
    if (selectedUnit && ((selectedUnit->IsA(AUnitBuilding::m_sClass) && !selectedUnit->IsWall()) || (selectedUnit->GetUnitFlags() & AUnit::UNITFLAG_DYING)))
    {
        unitSelection->SetSelectedUnit(0);
        selectedUnit = 0;
        m_oSelectedUnit = 0;
    }
    AUnitSelectionHudElement* hudElement = static_cast<AUnitSelectionHudElement*>(
        AGUISystem::GetGUISystem()->FindHudElement(&AUnitSelectionHudElement::m_sClass));
    hudElement->ResetSelection();
    int components = 0x5B24B;
    if (targetedUnit && targetedUnit->IsSelectable())
    {
        m_oPreviousUnit = targetedUnit->m_oProxy;
        hudElement->AddBoxSelectionUnit(m_oPreviousUnit, AUnitSelection::GetSelectionColour(static_cast<AUnitSelection::UnitSelectionColour>(1)));
        components = 0x59F4B;
        unitSelection->SetTargetedUnit(targetedUnit);
        unitSelection->SetTargetColour(static_cast<AUnitSelection::UnitSelectionColour>(1));
    }
    else if (m_oPreviousUnit.IsValid())
    {
        m_oPreviousUnit = 0;
        unitSelection->SetTargetedUnit(0);
    }
    if (selectedUnit)
    {
        m_oSelectedUnit = selectedUnit->m_oProxy;
        hudElement->AddBoxSelectionUnit(m_oSelectedUnit, AUnitSelection::GetSelectionColour(static_cast<AUnitSelection::UnitSelectionColour>(2)));
        ACameraManager::GetCameraManager()->SetCameraType(m_pFollowCameraClass);
        components = 0x59F4B;
    }
    else if (m_oSelectedUnit.IsValid())
    {
        ACameraManager::GetCameraManager()->SetCameraType(m_pWorldCameraClass);
        m_oHUDState.SetStatusMessage(Toshi::TLString());
        m_oHUDState.SetHintMessage(Toshi::TLString(), 0.00001f);
        m_oSelectedUnit = 0;
    }
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(components));
}
