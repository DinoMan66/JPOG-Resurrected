// AWorldCamera (SimJP.exe): the camera does not move up.
#include "AWorldCamera.h"
#include "TMath.h"

void AWorldCamera::InputPushUp(float amount)
{
}

const ACamera& AWorldCamera::operator=(const ACamera& other)
{
    const ACamera& result = ACamera::operator=(other);
    SetCameraFlags();
    SetFieldOfView(other.GetFieldOfView());
    Toshi::TMath::Clip(m_fTargetDistance, ConstMinDistance(), ConstMaxDistance());
    return result;
}
