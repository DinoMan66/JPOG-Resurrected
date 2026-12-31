// ACamera: the point that it looks at and its direction.
#include "ACamera.h"
#include "TMath.h"

extern "C" double __cdecl atan2(double y, double x);

void ACamera::SetFocalPoint(const Toshi::TVector3& point, bool interpolate)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    if (interpolate)
    {
        m_oTargetPosition = point;
        m_oStartFocalPoint = m_oFocalPoint;
        m_fFocalPointProgress = 0.0f;
        SetFlag(static_cast<FLAGS>(0), true);
    }
    else if (!GetFlag(static_cast<FLAGS>(0)))
    {
        m_oTargetPosition = point;
        m_oFocalPoint = point;
    }
    else
    {
        m_oTargetPosition.Lerp(m_oTargetPosition, point, -m_fFocalPointProgress + 1.0f);
    }
}

void ACamera::SetFacing(const Toshi::TQuaternion& facing)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    m_oDesiredOrientation = facing;
    m_oPreviousOrientation = facing;
    m_oStartOrientation = facing;
    m_oTargetOrientation = facing;
    SetFlag(static_cast<FLAGS>(0xF), true);
}

const Toshi::TQuaternion& ACamera::GetOrientation() const
{
    // The direction of the desired orientation as angles, plus the shake
    Toshi::TVector3 facing;
    Toshi::TQuaternion::RotateVector(facing, m_oDesiredOrientation, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    float angles[3];
    angles[0] = Toshi::TMath::ASin(-facing.y);
    angles[1] = static_cast<float>(atan2(facing.x, facing.z));
    angles[2] = 0.0f;
    float shaken[3];
    shaken[0] = angles[0] + m_afEulerShake[0];
    shaken[1] = angles[1] + m_afEulerShake[1];
    shaken[2] = angles[2] + m_afEulerShake[2];
    m_oPreviousOrientation.SetFromEulerYX(shaken);
    return m_oPreviousOrientation;
}

void ACamera::SetFacing(const Toshi::TVector3& facing)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    m_fPitch = Toshi::TMath::ASin(-facing.y);
    m_fRotation = static_cast<float>(atan2(facing.x, facing.z));
    m_unk108 = 0;
    m_oDesiredOrientation.SetFromEulerRollPitchYaw(m_fPitch, m_fRotation, 0.0f);
    m_oPreviousOrientation = m_oDesiredOrientation;
    m_oStartOrientation = m_oDesiredOrientation;
    m_oTargetOrientation = m_oDesiredOrientation;
    SetFlag(static_cast<FLAGS>(2), false);
}
