// ACamera: movement, with an interpolation when it is wanted.
#include "ACamera.h"
#include "TMath.h"

void ACamera::StopAllInterpolations()
{
    if (GetFlag(static_cast<FLAGS>(0)))
    {
        m_oFocalPoint = m_oTargetPosition;
        SetFlag(static_cast<FLAGS>(0), false);
    }
    if (GetFlag(static_cast<FLAGS>(1)))
    {
        m_fDistance = m_fTargetDistance;
        SetFlag(static_cast<FLAGS>(1), false);
    }
    if (GetFlag(static_cast<FLAGS>(2)))
    {
        m_oDesiredOrientation = m_oTargetOrientation;
        SetFlag(static_cast<FLAGS>(2), false);
    }
    if (GetFlag(static_cast<FLAGS>(3)))
    {
        m_fProjectionCentreX = m_fDesiredProjectionCentreX = m_fTargetProjectionCentreX;
        m_fProjectionCentreY = m_fDesiredProjectionCentreY = m_fTargetProjectionCentreY;
        SetFlag(static_cast<FLAGS>(3), false);
    }
}

void ACamera::GetTargetRay(Toshi::TVector3& origin, Toshi::TVector3& direction) const
{
    origin = GetPosition();
    Toshi::TQuaternion::RotateVector(direction, GetOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}

void ACamera::SetProjectionCentre(float x, float y, bool interpolate)
{
    if (interpolate)
    {
        m_fTargetProjectionCentreX = x;
        m_fTargetProjectionCentreY = y;
        m_fStartProjectionCentreX = m_fProjectionCentreX;
        m_fStartProjectionCentreY = m_fProjectionCentreY;
        m_fProjectionCentreProgress = 0.0f;
        SetFlag(static_cast<FLAGS>(3), true);
    }
    else
    {
        m_fProjectionCentreX = x;
        m_fProjectionCentreY = y;
        SetFlag(static_cast<FLAGS>(3), false);
    }
}

float ACamera::GetRotation()
{
    if (GetFlag(static_cast<FLAGS>(0xF)) == true)
    {
        m_oDesiredOrientation.GetEulerXYZ(&m_fPitch);
        Toshi::TMath::NormaliseAngle(m_fRotation);
        SetFlag(static_cast<FLAGS>(0xF), false);
    }
    return m_fRotation;
}

float ACamera::GetPitch()
{
    if (GetFlag(static_cast<FLAGS>(0xF)) == true)
    {
        m_oDesiredOrientation.GetEulerXYZ(&m_fPitch);
        SetFlag(static_cast<FLAGS>(0xF), false);
    }
    return m_fPitch;
}

void ACamera::SetRotation(float rotation, bool interpolate, bool unk)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    if (interpolate)
    {
        if (unk != GetFlag(static_cast<FLAGS>(5)))
        {
            SetFlag(static_cast<FLAGS>(4), true);
        }
        m_fRotation = rotation;
        m_oStartOrientation = m_oDesiredOrientation;
        m_oTargetOrientation.SetFromEulerYX(&m_fPitch);
        SetFlag(static_cast<FLAGS>(2), true);
        m_fOrientationProgress = 0.0f;
    }
    else
    {
        m_fRotation = rotation;
        Toshi::TMath::NormaliseAngle(m_fRotation);
        m_oDesiredOrientation.SetFromEulerYX(&m_fPitch);
    }
}

void ACamera::SetPitch(float pitch, bool interpolate)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    if (interpolate)
    {
        m_fPitch = pitch;
        m_oTargetOrientation.SetFromEulerYX(&m_fPitch);
        m_oStartOrientation = m_oDesiredOrientation;
        m_fPitchProgress = 0.0f;
        m_fOrientationProgress = 0.0f;
        SetFlag(static_cast<FLAGS>(2), true);
    }
    else
    {
        m_fPitch = pitch;
        Toshi::TMath::Clip(m_fPitch, ConstMinPitch(), ConstMaxPitch());
        m_oDesiredOrientation.SetFromEulerYX(&m_fPitch);
    }
}

// The camera has no altitude of its own: only the argument is clipped
void ACamera::SetAltitude(float altitude, bool)
{
    Toshi::TMath::Clip(altitude, ConstMinAltitude(), ConstMaxAltitude());
}

void ACamera::MoveForwardsHorizontal(float distance)
{
    Toshi::TVector3 direction;
    Toshi::TQuaternion::RotateVector(direction, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    direction.y = 0.0f;
    direction.Normalise();
    direction.Multiply(distance);
    if ((m_uiCameraFlags & 1) == true)
    {
        m_oTargetPosition.Add(direction);
    }
    else
    {
        direction.Add(m_oFocalPoint);
        SetFocalPoint(direction, false);
    }
}

void ACamera::MoveRightHorizontal(float distance)
{
    Toshi::TVector3 forwards;
    Toshi::TQuaternion::RotateVector(forwards, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    forwards.y = 0.0f;
    forwards.Normalise();
    Toshi::TVector3 right;
    right.CrossProduct(forwards, Toshi::TVector3::VEC_NEGY);
    right.Multiply(distance);
    if ((m_uiCameraFlags & 1) == true)
    {
        m_oTargetPosition.Add(right);
    }
    else
    {
        right.Add(m_oFocalPoint);
        SetFocalPoint(right, false);
    }
}

void ACamera::MoveUp(float distance)
{
    Toshi::TVector3 point = m_oFocalPoint;
    point.y += -distance;
    SetFocalPoint(point, false);
}

void ACamera::SetDefaultValues()
{
    m_fDistance = ConstDefaultDistance();
    SetRotation(0.0f, false, false);
    SetPitch(ConstDefaultPitch(), false);
}

void ACamera::GetHorizontalRight(Toshi::TVector3& right) const
{
    Toshi::TVector3 forwards;
    Toshi::TQuaternion::RotateVector(forwards, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    forwards.y = 0.0f;
    forwards.Normalise();
    right.CrossProduct(forwards, Toshi::TVector3::VEC_NEGY);
}
