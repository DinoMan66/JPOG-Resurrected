// ACamera: the directions of the view.
#include "ACamera.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TVector.h"

void ACamera::GetFacing(Toshi::TVector3& facing) const
{
    Toshi::TQuaternion::RotateVector(facing, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}

void ACamera::GetHorizontalForward(Toshi::TVector3& forward) const
{
    Toshi::TQuaternion::RotateVector(forward, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    forward.y = 0.0f;
    forward.Normalise();
}

ACamera::ACamera()
    : m_fDistance(0.0f),
      m_oTargetPosition(Toshi::TVector3::VEC_ZERO),
      m_fTargetDistance(0.0f),
      m_iZoomLevel(1),
      m_iDirection(0),
      m_unk4C(Toshi::TVector3::VEC_ZERO),
      m_uiCameraFlags(0),
      m_oDesiredOrientation(Toshi::TQuaternion::IDENTITY),
      m_fDesiredProjectionCentreX(0.5f),
      m_fProjectionCentreX(0.5f),
      m_fDesiredProjectionCentreY(0.5f),
      m_fProjectionCentreY(0.5f),
      m_fTargetProjectionCentreX(0.5f),
      m_fTargetProjectionCentreY(0.5f),
      m_fStartProjectionCentreX(0.5f),
      m_fStartProjectionCentreY(0.5f),
      m_fProjectionCentreProgress(0.0f),
      m_oFocalPoint(START_POSITION),
      m_oStartFocalPoint(Toshi::TVector3::VEC_ZERO),
      m_fFocalPointProgress(0.0f),
      m_fDistanceInterp(0.0f),
      m_fRotationInterp(0.0f),
      m_fPitchProgress(0.0f),
      m_fRotationVelocity(0.0f),
      m_fFieldOfView(DEFAULT_FIELDOFVIEW),
      m_unk36C(0)
{
    m_fPitch = 0.0f;
    m_afEulerShake[0] = 0.0f;
    m_afStartEuler[0] = 0.0f;
    m_fRotation = 0.0f;
    m_afEulerShake[1] = 0.0f;
    m_afStartEuler[1] = 0.0f;
    m_unk108 = 0;
    m_afEulerShake[2] = 0.0f;
    m_afStartEuler[2] = 0.0f;
    SetFlag(static_cast<FLAGS>(15), true);
    SetFlag(static_cast<FLAGS>(10), true);
    SetFlag(static_cast<FLAGS>(16), true);
    SetFlag(static_cast<FLAGS>(22), true);
}
