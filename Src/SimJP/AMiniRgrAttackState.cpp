// AMiniRgrAttackState: the mini game of attacking from the helicopter.
#include "AMiniRgrAttackState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniRgrAttackState)

void AMiniRgrAttackState::SetSedateFlags(unsigned int flags)
{
    m_uiSedateFlags = flags;
}

void AMiniRgrAttackState::SetRetireFlags(unsigned int flags)
{
    m_uiRetireFlags = flags;
}

bool AMiniRgrAttackState::IsShootMode(AMiniRgrAttackState::Mode mode)
{
    if (mode == 3 || mode == 4 || mode == 5 || mode == 6)
    {
        return true;
    }
    return false;
}

bool AMiniRgrAttackState::IsUtilMode(AMiniRgrAttackState::Mode mode)
{
    if (mode == 7 || mode == 8 || mode == 9 || mode == 10)
    {
        return true;
    }
    return false;
}

void AMiniRgrAttackState::GetTargetPos(Toshi::TVector3& position)
{
    position = m_oTargetPos;
}

void AMiniRgrAttackState::ClearState_UserDriveVehicle()
{
    AMiniGameState::ClearState_UserDriveVehicle();
}

void AMiniRgrAttackState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
}

AUnitHelicopterCommon* AMiniRgrAttackState::GetCopter() const
{
    return (AUnitHelicopterCommon*)GetOwner();
}

bool AMiniRgrAttackState::IsCameraMoveRunning() const
{
    return m_pCameraMove->m_bRunning || m_unk908 == 5;
}
