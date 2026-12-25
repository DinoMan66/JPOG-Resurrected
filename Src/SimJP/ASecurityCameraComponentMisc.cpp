// ASecurityCameraComponent: the camera's own model and view.
#include "ASecurityCameraComponent.h"
#include "AActiveUnit.h"
#include "AUnitBuilding.h"

void ASecurityCameraComponent::ShowCameraAttachment()
{
    GetCameraUnit()->SetVisible(true);
}

void ASecurityCameraComponent::HideCameraAttachment()
{
    GetCameraUnit()->SetVisible(false);
}

void ASecurityCameraComponent::CanViewCameraVision(bool& canView, bool&)
{
    canView = !GetOwnerBuilding()->IsDamagedStopWorking();
}
