// AScopeCamera: the aiming camera used from a jeep or helicopter.
#include "AScopeCamera.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AScopeCamera)

void AScopeCamera::SetVertBoundAngleDown(float angle)
{
    m_fVertBoundAngleDown = angle;
}

void AScopeCamera::SetVertBoundAngleUp(float angle)
{
    m_fVertBoundAngleUp = angle;
}

void AScopeCamera::SetHorizBoundAngle(float angle)
{
    m_fHorizBoundAngle = angle;
}

float AScopeCamera::ConstDefaultDistance() const
{
    return 0.0f;
}

bool AScopeCamera::ConstClipToWorld() const
{
    return false;
}

float AScopeCamera::ConstMinDistance() const
{
    return -100.0f;
}

float AScopeCamera::ConstMaxDistance() const
{
    return 100.0f;
}

float AScopeCamera::ConstMaxAltitude() const
{
    return -100.0f;
}

float AScopeCamera::ConstMinAltitude() const
{
    return -1.0f;
}

int AScopeCamera::GetTargetSelectionType() const
{
    return 1;
}

const Toshi::TVector2& AScopeCamera::GetAimCursorInScreenCoords() const
{
    return m_oAimCursor;
}

void AScopeCamera::MoveViewFree(float x, float y)
{
    f51dfb0(x, y, true);
}

bool AScopeCamera::IsAimCursorLocked() const
{
    return GetFlag(static_cast<FLAGS>(0x11));
}

void AScopeCamera::InputPushLeft(float amount)
{
    f51dfb0(-amount, 0.0f, false);
}

void AScopeCamera::InputPushRight(float amount)
{
    f51dfb0(amount, 0.0f, false);
}

void AScopeCamera::InputPushBackwards(float amount)
{
    f51dfb0(0.0f, -amount, false);
}

void AScopeCamera::InputPushForwards(float amount)
{
    f51dfb0(0.0f, amount, false);
}

void AScopeCamera::SnapFacingToBaseFacing()
{
    m_fAimYaw = 0.0f;
    m_fAimPitch = 0.0f;
}

void AScopeCamera::SetBaseFacing(const Toshi::TVector3& facing)
{
    m_oBaseFacing = facing;
}

void AScopeCamera::SetBasePosition(const Toshi::TVector3& position)
{
    m_oBasePosition = position;
}

void AScopeCamera::UpdatePosition()
{
    f50b260(m_oBasePosition, false);
}

void AScopeCamera::ClampCameraFacingToBounds()
{
    bool clampedX;
    bool clampedY;
    ClampCameraFacingToBounds(clampedX, clampedY);
}
