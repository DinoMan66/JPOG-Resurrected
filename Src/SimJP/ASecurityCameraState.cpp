// ASecurityCameraState: the state in which the player looks through a security camera.
#include "ASecurityCameraState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASecurityCameraState)

bool ASecurityCameraState::IsRecordIconOn()
{
    return m_bRecordIconOn;
}

void ASecurityCameraState::SetCameraViewState(ASecurityCameraState::CameraViewState state)
{
    m_eCameraViewState = state;
}

ASecurityCameraComponent* ASecurityCameraState::GetCameraComponent()
{
    return m_pCameraComponent;
}

void ASecurityCameraState::ToggleRecordIcon()
{
    m_bRecordIconOn = false;
}

bool ASecurityCameraState::IsCameraViewState(ASecurityCameraState::CameraViewState state)
{
    if (m_eCameraViewState == state)
    {
        return true;
    }
    return false;
}

ASecurityCameraState::~ASecurityCameraState()
{
}
