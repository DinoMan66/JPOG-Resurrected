// ATurretControlState: small functions.
#include "AStateClasses.h"
#include "ATurretComponent.h"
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

// Turning, raising and firing the turret; the rest is input for a security camera
bool ATurretControlState::ProcessInput_View(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    bool handled = true;
    int type = event->GetEventType();
    if (type == 0)
    {
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x46)) == true ||
            IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0xB)) == true)
        {
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.1f, 0.1f);
            static_cast<ATurretComponent*>(m_pCameraComponent)->FireTurret(event->GetEventType());
        }
        else
        {
            handled = false;
        }
    }
    else if (type == 2)
    {
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x46)) == true ||
            IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0xB)) == true)
        {
            static_cast<ATurretComponent*>(m_pCameraComponent)->FireTurret(event->GetEventType());
        }
        else
        {
            handled = false;
        }
    }
    else if (type == 4)
    {
        if (event->GetDoodad() != 0x3000B)
        {
            handled = false;
        }
        else if (m_eCameraViewState == 0)
        {
            Toshi::TVector2 movement = TransformMouseInput_MoveScopeCamera(event, inputMap);
            ATurretComponent* turret = static_cast<ATurretComponent*>(m_pCameraComponent);
            turret->TurnTurret(movement.x);
            turret->PitchTurret(-movement.y);
        }
    }
    else if (type == 3)
    {
        if ((event->GetDoodad() == 0x10019 || event->GetDoodad() == 0x20001) && m_eCameraViewState == 0)
        {
            Toshi::TVector2 movement = TransformStickInput_MoveScopeCamera(event, inputMap);
            ATurretComponent* turret = static_cast<ATurretComponent*>(m_pCameraComponent);
            turret->TurnTurret(movement.x);
            turret->PitchTurret(-movement.y);
        }
    }
    else
    {
        handled = false;
    }
    if (!handled)
    {
        return ASecurityCameraState::ProcessInput_View(event, inputMap);
    }
    return handled;
}
