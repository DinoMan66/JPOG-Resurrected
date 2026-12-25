// ASecurityCameraState: shows the camera model again when the view is left.
#include "ASecurityCameraState.h"
#include "AScopeCamera.h"
#include "ASecurityCameraComponent.h"

void ASecurityCameraState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
    if (m_pCameraComponent)
    {
        m_pCameraComponent->ShowCameraAttachment();
    }
}

void ASecurityCameraState::AttachScopeCamera()
{
    SetScopeCameraAttachPoint(GetOwner(), sm_sCameraLocatorName, false);
    SetState_View();
    GetScopeCamera()->SetHorizBoundAngle(-1.0f);
    if (m_pCameraComponent)
    {
        m_pCameraComponent->HideCameraAttachment();
    }
}
