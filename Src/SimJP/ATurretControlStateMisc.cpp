// ATurretControlState: small functions.
#include "AStateClasses.h"
#include "TMath.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ALocatorSet.h"
#include "ALocator.h"
#include "AAnimatableObject.h"
#include "AScopeCamera.h"
#include "ASecurityCameraComponent.h"

void ATurretControlState::AttachScopeCamera()
{
    ASecurityCameraComponent* camera = m_pCameraComponent;
    camera->ShowCameraAttachment();
    m_pCameraLocator = camera->GetCameraUnit()->m_pAnimatableObject->GetLocatorSet()->GetLocator(Toshi::TCString("bld_loc4"));
    SetScopeCameraAttachPoint(camera->GetCameraUnit(), Toshi::TCString("bld_loc4"), true);
    SetState_View();
    GetScopeCamera()->SetHorizBoundAngle(-1.0f);
}

extern AApplication g_oTheApp;

void ATurretControlState::OnActivate()
{
    ASecurityCameraState::OnActivate();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x46), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    m_oTimeLeftHud.SetVisible(true);
    m_oTimeLeftHud.SetPosition(AGUISystem::SCREEN_MARGIN_LEFT, AGUISystem::SCREEN_MARGIN_TOP);
    GetScopeCamera()->SetHorizBoundAngle(-1.0f);
    GetScopeCamera()->SetVertBoundAngleDown(Toshi::TMath::HALF_PI * 0.25f);
    GetScopeCamera()->SetVertBoundAngleUp(Toshi::TMath::HALF_PI * 0.25f);
    g_oTheApp.GetRootTask()->GetGameController()->UseCameraManagerAsTarget(true);
}
