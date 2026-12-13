// AFollowState: the state in which the camera follows a unit.
#include "AFollowState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFollowState)

void AFollowState::UpdateSelection()
{
}

AUnit* AFollowState::GetSelectedUnit()
{
    if (m_pSelectedUnit != 0)
    {
        return m_pSelectedUnit->m_pUnit;
    ;}
    return 0;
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
