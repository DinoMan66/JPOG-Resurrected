// AFollowCamera (SimJP.exe): the camera does not move up.
#include "AFollowCamera.h"

void AFollowCamera::InputPushUp(float amount)
{
}

void AFollowCamera::LockVertAngle(float angle, float maximum)
{
    SetFlag(static_cast<FLAGS>(7), false);
    m_bVertAngleLocked = true;
    m_fVertLockAngle = angle;
    m_unk3E4 = maximum;
}
