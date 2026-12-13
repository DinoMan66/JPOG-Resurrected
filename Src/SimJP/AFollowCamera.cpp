// AFollowCamera: the camera that follows a unit.
#include "AFollowCamera.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFollowCamera)

float AFollowCamera::GetVertMaxLockAngle()
{
    return m_fVertLockAngle;
}

float AFollowCamera::GetVertMinLockAngle()
{
    return m_fVertLockAngle;
}

void AFollowCamera::SetForwardsOffsetHack(float offset)
{
    m_fForwardsOffset = offset;
}

void AFollowCamera::InputPushDown(float amount)
{
}

float AFollowCamera::ConstDefaultPitch() const
{
    return m_fDefaultPitch;
}

void AFollowCamera::UnlockVertAngle()
{
    m_bVertAngleLocked = false;
}

void AFollowCamera::RotationLockAsOffset(bool lock)
{
    m_bRotationLockAsOffset = lock;
    m_fRotationOffset = 0.0f;
}

float AFollowCamera::ConstMaxPitch() const
{
    float pitch = 0.0f;
    if (m_bVertAngleLocked)
        pitch = m_fDefaultPitch;
    return pitch;
}

AFollowCamera::~AFollowCamera()
{
}
