// ACamera: saving and loading.
#include "ACamera.h"
#include "ASaveData.h"

bool ACamera::Serialise(ASaveData& data)
{
    data.PutValue("Distance", m_fDistance);
    data.PutValue("DestinationFocalPoint", m_oTargetPosition);
    data.PutValue("DestinationDistance", m_fTargetDistance);
    data.PutValue("EulerShake", m_afEulerShake, 3);
    data.PutValue("ZoomLevel", m_iZoomLevel);
    data.PutValue("Direction", m_iDirection);
    data.PutValue("Flags", m_uiCameraFlags);
    data.PutValue("DesiredOrientation", m_oDesiredOrientation);
    data.PutValue("ActualOrientation", m_oPreviousOrientation);
    data.PutValue("DesiredPosition", m_oDesiredPosition);
    data.PutValue("ActualPosition", m_oActualPosition);
    data.PutValue("DesiredProjectionCentreX", m_fDesiredProjectionCentreX);
    data.PutValue("DesiredProjectionCentreY", m_fDesiredProjectionCentreY);
    data.PutValue("ActualProjectionCentreX", m_fProjectionCentreX);
    data.PutValue("ActualProjectionCentreY", m_fProjectionCentreY);
    data.PutValue("FocalPoint", m_oFocalPoint);
    data.PutValue("StartFocalPoint", m_oStartFocalPoint);
    data.PutValue("Euler", &m_fPitch, 3);
    data.PutValue("StartEuler", m_afStartEuler, 3);
    data.PutValue("StartDistance", m_fStartDistance);
    data.PutValue("StartAltitude", m_fStartAltitude);
    data.PutValue("FocalPointInterp", m_fFocalPointProgress);
    data.PutValue("DistanceInterp", m_fDistanceInterp);
    data.PutValue("RotationInterp", m_fRotationInterp);
    data.PutValue("PitchInterp", m_fPitchProgress);
    data.PutValue("RotationVelocity", m_fRotationVelocity);
    data.PutValue("FieldOfView", m_fFieldOfView);
    return true;
}

bool ACamera::Deserialise(ASaveData& data)
{
    data.GetValue("Distance", m_fDistance);
    data.GetValue("DestinationFocalPoint", m_oTargetPosition);
    data.GetValue("DestinationDistance", m_fTargetDistance);
    data.GetValue("EulerShake", m_afEulerShake, 3);
    data.GetValue("ZoomLevel", m_iZoomLevel);
    data.GetValue("Direction", m_iDirection);
    data.GetValue("Flags", m_uiCameraFlags);
    data.GetValue("DesiredOrientation", m_oDesiredOrientation);
    data.GetValue("ActualOrientation", m_oPreviousOrientation);
    data.GetValue("DesiredPosition", m_oDesiredPosition);
    data.GetValue("ActualPosition", m_oActualPosition);
    data.GetValue("DesiredProjectionCentreX", m_fDesiredProjectionCentreX);
    data.GetValue("DesiredProjectionCentreY", m_fDesiredProjectionCentreY);
    data.GetValue("ActualProjectionCentreX", m_fProjectionCentreX);
    data.GetValue("ActualProjectionCentreY", m_fProjectionCentreY);
    data.GetValue("FocalPoint", m_oFocalPoint);
    data.GetValue("StartFocalPoint", m_oStartFocalPoint);
    data.GetValue("Euler", &m_fPitch, 3);
    data.GetValue("StartEuler", m_afStartEuler, 3);
    data.GetValue("StartDistance", m_fStartDistance);
    data.GetValue("StartAltitude", m_fStartAltitude);
    data.GetValue("FocalPointInterp", m_fFocalPointProgress);
    data.GetValue("DistanceInterp", m_fDistanceInterp);
    data.GetValue("RotationInterp", m_fRotationInterp);
    data.GetValue("PitchInterp", m_fPitchProgress);
    // version 1.0 also had the interpolation of the altitude
    if (data.GetClassVersionMajor(m_sClass) == 1 && data.GetClassVersionMinor(m_sClass) <= 0)
    {
        float altitudeInterp;
        data.GetValue("AltitudeInterp", altitudeInterp);
    }
    data.GetValue("RotationVelocity", m_fRotationVelocity);
    data.GetValue("FieldOfView", m_fFieldOfView);
    return true;
}
