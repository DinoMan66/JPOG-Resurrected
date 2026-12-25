// AFollowState: the parts of the HUD that this state shows.
#include "AFollowState.h"
#include "AParkManager.h"
#include "AUnitSelection.h"
#include "AUnit.h"

void AFollowState::OnInsertion()
{
    AGameState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x59F4B));
}

void AFollowState::SetSelectedUnit(AUnit* unit)
{
    if (unit && !unit->IsDying())
    {
        AParkManager::GetUnitSelection()->SetSelectedUnit(unit);
        m_pSelectedUnit = unit->m_oProxy;
        UpdateSelection();
    }
}
