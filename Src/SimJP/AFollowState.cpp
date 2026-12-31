// AFollowState: the state in which the camera follows a unit.
#include "AFollowState.h"
#include "AParkManager.h"
#include "AUnitSelection.h"
#include "ACameraManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFollowState)

void AFollowState::UpdateSelection()
{
}

AUnit* AFollowState::GetSelectedUnit()
{
    return m_pSelectedUnit == 0 ? 0 : m_pSelectedUnit->GetUnit();
}

void AFollowState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}

void AFollowState::OnRemoval()
{
    AGameState::OnRemoval();
}

void AFollowState::FlushUnitProxy()
{
    m_pSelectedUnit = 0;
}

bool AFollowState::OnUpdate(float deltaTime)
{
    bool result = AScrollingState::OnUpdate(deltaTime);
    if (m_pSelectedUnit == 0 || m_pSelectedUnit->GetUnit() == 0 ||
        (m_pSelectedUnit->GetUnit()->GetUnitFlags() & AUnit::UNITFLAG_DYING) != 0)
    {
        RemoveSelf();
    }
    return result;
}

// The selected unit is followed; without one, the last unit is, while it is alive
void AFollowState::OnActivate()
{
    AUnit* unit = AParkManager::GetUnitSelection()->GetSelectedUnit();
    if (unit != 0)
    {
        m_pSelectedUnit = unit->m_oProxy;
    }
    else if (m_pSelectedUnit == 0 || m_pSelectedUnit->GetUnit() == 0 ||
             (m_pSelectedUnit->GetUnit()->GetUnitFlags() & AUnit::UNITFLAG_DYING) != 0)
    {
        m_pSelectedUnit = 0;
        return;
    }
    ACameraManager::GetCameraManager()->SetCameraType(Toshi::TCString("AFollowCamera"));
    AParkManager::GetUnitSelection()->SetSelectionType((AUnitSelection::UnitSelectionType)2);
    AScrollingState::OnActivate();
}
