// AScopeCamera: the aiming camera used from a jeep or helicopter.
#include "AScopeCamera.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AScopeCamera)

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
    MoveAim(x, y, true);
}

bool AScopeCamera::IsAimCursorLocked() const
{
    return GetFlag(static_cast<FLAGS>(0x11));
}

void AScopeCamera::InputPushLeft(float amount)
{
    MoveAim(-amount, 0.0f, false);
}

void AScopeCamera::InputPushRight(float amount)
{
    MoveAim(amount, 0.0f, false);
}

void AScopeCamera::InputPushBackwards(float amount)
{
    MoveAim(0.0f, -amount, false);
}

void AScopeCamera::InputPushForwards(float amount)
{
    MoveAim(0.0f, amount, false);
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
    SetFocalPoint(m_oBasePosition, false);
}

void AScopeCamera::ClampCameraFacingToBounds()
{
    bool clampedX;
    bool clampedY;
    ClampCameraFacingToBounds(clampedX, clampedY);
}

void AScopeCamera::SetAimToCentre()
{
    ACamera::GetGuiScreenSize(m_oAimCursor);
    m_oAimCursor.Multiply(0.5f);
}

const ACamera& AScopeCamera::operator=(const ACamera& other)
{
    AWorldCamera::operator=(other);
    SetDistance(0.0f, false);
    return *this;
}

void AScopeCamera::SetZoomEffect(float zoom)
{
    SetFieldOfView(ACamera::DEFAULT_FIELDOFVIEW / zoom);
    ClampCameraFacingToBounds();
}

void AScopeCamera::LockAimCursor(bool lock)
{
    SetFlag(static_cast<FLAGS>(0x11), lock);
    if (lock)
    {
        SnapFacingToAimCursor();
        SetAimToCentre();
    }
}
