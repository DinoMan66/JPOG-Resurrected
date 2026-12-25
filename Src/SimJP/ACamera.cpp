// ACamera: base class of the game cameras.
#include "TMath.h"
#include "ACamera.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ACamera)

void ACamera::ClipFocalPoint(Toshi::TVector3& point)
{
}

void ACamera::SetRotationDirect(float rotation)
{
    m_fRotation = rotation;
}

void ACamera::SetPitchDirect(float pitch)
{
    m_fPitch = pitch;
}

void ACamera::SetFPAboveTerrain(bool enable)
{
    SetFlag(static_cast<FLAGS>(8), enable);
}

void ACamera::SetLockDefaultPitch(bool enable)
{
    SetFlag(static_cast<FLAGS>(6), enable);
}

void ACamera::SetFlag(FLAGS flag, bool enable)
{
    if (enable)
    {
        m_uiCameraFlags |= 1 << flag;
    }
    else
    {
        m_uiCameraFlags &= ~(1 << flag);
    }
}

const Toshi::TQuaternion& ACamera::GetDesiredOrientation() const
{
    return m_oDesiredOrientation;
}

void ACamera::IncreaseDistance(float amount)
{
    float distance = m_fDistance + amount;
    SetDistance(distance, false);
}

void ACamera::RotateVPUp(float amount)
{
    SetPitch(m_fPitch + amount, false);
}

void ACamera::RotateVPRight(float amount)
{
    SetRotation(m_fRotation + amount, false, false);
}

bool ACamera::GetFlag(FLAGS flag) const
{
    return (m_uiCameraFlags & (1 << flag)) != 0;
}

void ACamera::InputZoomOut()
{
}

void ACamera::InputZoomOut(float amount)
{
}

void ACamera::InputZoomIn()
{
}

void ACamera::InputZoomIn(float amount)
{
}

void ACamera::InputRotateDown()
{
}

void ACamera::InputRotateDown(float amount)
{
}

void ACamera::InputRotateUp()
{
}

void ACamera::InputRotateUp(float amount)
{
}

void ACamera::InputRotateRight()
{
}

void ACamera::InputRotateRight(float amount)
{
}

void ACamera::InputRotateLeft()
{
}

void ACamera::InputRotateLeft(float amount)
{
}

void ACamera::InputPushDown(float amount)
{
}

void ACamera::InputPushUp(float amount)
{
}

void ACamera::InputPushLeft(float amount)
{
}

void ACamera::InputPushRight(float amount)
{
}

void ACamera::InputPushBackwards(float amount)
{
}

void ACamera::InputPushForwards(float amount)
{
}

void ACamera::SetFollowDistance()
{
}

AUnit* ACamera::GetFollowUnit()
{
    return 0;
}

bool ACamera::OnCreate()
{
    return false;
}

void ACamera::SetIgnoreTerrain(bool ignore)
{
    if (ignore != true)
    {
        m_uiCameraFlags &= ~0x800;
    }
    else
    {
        m_uiCameraFlags |= 0x800;
    }
}

void ACamera::SetWideScreenMode(bool enable)
{
    SetFlag(static_cast<FLAGS>(0x13), enable);
}

void ACamera::SetAutoFieldOfView(bool enable)
{
    SetFlag(static_cast<FLAGS>(0x16), enable);
}

void ACamera::SetFieldOfView(float fieldOfView)
{
    m_fFieldOfView = fieldOfView;
}

void ACamera::GetFacing(Toshi::TQuaternion& facing)
{
    facing = m_oDesiredOrientation;
}

void ACamera::GetTargetPosition(Toshi::TVector3& position) const
{
    position = m_oTargetPosition;
}

int ACamera::GetTargetSelectionType() const
{
    return 0;
}

float ACamera::GetDistance() const
{
    return m_fDistance;
}

float ACamera::GetProjectionCentreY() const
{
    return m_fProjectionCentreY;
}

float ACamera::GetProjectionCentreX() const
{
    return m_fProjectionCentreX;
}

const Toshi::TVector3& ACamera::GetFocalPoint() const
{
    return m_oFocalPoint;
}

void ACamera::SetFieldOfViewDegrees(float degrees)
{
    m_fFieldOfView = Toshi::TMath::PI / 180.0f * degrees;
}

const Toshi::TVector2& ACamera::GetAimCursorInScreenCoords() const
{
    return Toshi::TVector2::VEC_ZERO;
}

// A shake from input is added to the shakes already running
void ACamera::InputShake(const AShakeData& shake)
{
    AddShake(shake, false);
}

void ACamera::CopyFromPrevious(ACamera& previous)
{
    *this = previous;
}

ACamera::~ACamera()
{
}

const Toshi::TVector3& ACamera::GetDesiredPosition() const
{
    Toshi::TQuaternion::RotateVector(m_oDesiredPosition, m_oDesiredOrientation, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    m_oDesiredPosition.Negate();
    m_oDesiredPosition.Multiply(m_fDistance);
    m_oDesiredPosition.Add(m_oFocalPoint);
    return m_oDesiredPosition;
}
