// ATacMapCamera (SimJP.exe): the camera does not move up, and the constants of the class.
#include "ATacMapCamera.h"
#include "TMath.h"

const float ATacMapCamera::scm_fRotateSpeed = 2.0f;

void ATacMapCamera::InputPushUp(float amount)
{
}

bool ATacMapCamera::OnUpdate(float deltaTime)
{
    ACamera::OnUpdate(m_fUpdateModifier * deltaTime);
    if (m_bZoomingOut == true)
    {
        if (m_fDistance >= m_fZoomTarget)
        {
            m_unk3E4 = true;
            m_bZoomingOut = false;
        }
        else
        {
            AWorldCamera::InputZoomOut(m_fUpdateModifier * deltaTime);
        }
    }
    return true;
}

const ACamera& ATacMapCamera::operator=(const ACamera& other)
{
    const ACamera& copy = AWorldCamera::operator=(other);
    BackupVariables();
    SetFlag(static_cast<FLAGS>(6), false);
    SetFlag(static_cast<FLAGS>(8), false);
    SetPitch(-Toshi::TMath::PI * 0.5f, true);
    SetDistance(ConstMaxDistance() * 0.6f, true);
    return copy;
}
