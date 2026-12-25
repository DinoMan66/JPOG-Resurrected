// AFollowState: the state in which the camera follows a unit.
#include "AFollowState.h"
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
