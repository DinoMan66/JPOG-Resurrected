// AMiniGameState: input, the cameras and the changes of state.
#include "AMiniGameState.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ACameraManager.h"
#include "AFreeCamera.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "ALocatorSet.h"
#include "AMiniGameFollowCamera.h"
#include "AParam.h"
#include "AParams.h"
#include "ARootTask.h"
#include "AScopeCamera.h"
#include "AActiveUnit.h"
#include "AUnitVehicle.h"
#include "TGUIScreen.h"

extern AApplication g_oTheApp;

extern const char* g_83f620;

bool AMiniGameState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    bool handled;
    switch (m_eState)
    {
    case STATE_SHOOT:
        handled = ProcessInput_Shoot(event, inputMap);
        break;
    case STATE_USER_DRIVE_VEHICLE:
        handled = ProcessInput_UserDriveVehicle(event, inputMap);
        break;
    case STATE_CAMERA:
    case STATE_VIEW:
        handled = ProcessInput_View(event, inputMap);
        break;
    case STATE_TAKE_PHOTO:
        handled = ProcessInput_TakePhoto(event, inputMap);
        break;
    default:
        handled = false;
        break;
    }
    if (!handled)
    {
        if (event->GetEventType() == 0 || event->GetEventType() == 2)
        {
            if (event->GetDoodad() == 0x30001)
            {
                handled = ProcessCommand(m_oHUDState.GetContextCommand(2), 0);
            }
            else if (event->GetDoodad() == 0x30002)
            {
                handled = ProcessCommand(m_oHUDState.GetContextCommand(3), 0);
            }
            else
            {
                handled = false;
            }
        }
        else
        {
            handled = false;
        }
    }
    if (!handled)
    {
        return AGameState::ProcessInput(event, inputMap);
    }
    return true;
}

void AMiniGameState::OnDeactivate()
{
    Imp_ClearState(m_eState);
    AGUISystem::GetGUISystem()->GetScreen()->SetPointerVisible(true);
    HideHudElements();
    MiniGameEvent event;
    event.m_iType = 1;
    m_oMiniGameEmitter.Throw(event);
    SetCameraType(static_cast<CameraType>(0));
    m_unk772 = 0;
    HideHintMessage();
}

AParam AMiniGameState::SetMiniGameParam(const Toshi::TCString& name, const AParams& parameters, AParams& results)
{
    if (name.CompareNoCase(g_83f620, -1) == 0)
    {
        SetIsScenario(parameters.GetParam(1).GetBool());
        return AParam(true);
    }
    return AParam(0);
}

void AMiniGameState::EnableFadeIn()
{
    m_unk675 = true;
    m_unk67C = 1.0f;
    m_unk678 = -1.0f;
    m_unk680 = 2.5f;
    m_oPaintListener.Disconnect();
    m_oPaintListener.Connect(g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaintHandler, 0);
}

void AMiniGameState::SetState_Shoot()
{
    SetCameraType(static_cast<CameraType>(2));
    g_oTheApp.GetRootTask()->GetGameController()->UseCameraManagerAsTarget(true);
    LoadNextRound();
    m_eState = STATE_SHOOT;
}

void AMiniGameState::SetState_UserDriveVehicle()
{
    SetCameraType(static_cast<CameraType>(1));
    AUnit* owner = GetOwner();
    AUnitVehicle* vehicle = (owner->GetUnitFlags() & 0x4000) ? static_cast<AUnitVehicle*>(owner) : 0;
    if (vehicle)
    {
        vehicle->CmdRequestUserControl();
    }
    m_eState = STATE_USER_DRIVE_VEHICLE;
}

void AMiniGameState::ClearState_UserDriveVehicle()
{
    AUnit* owner = GetOwner();
    AUnitVehicle* vehicle = (owner->GetUnitFlags() & 0x4000) ? static_cast<AUnitVehicle*>(owner) : 0;
    if (vehicle->UserHasControl())
    {
        vehicle->CmdRemoveUserControl();
    }
}

void AMiniGameState::ClearState_TakePhoto()
{
    m_unk720 = 0;
    m_bUnk5A = false;
    m_aPhotoHuds[0].SetVisible(false);
    m_aPhotoHuds[1].SetVisible(false);
    m_aPhotoHuds[2].SetVisible(false);
    m_aPhotoHuds[3].SetVisible(false);
}

void AMiniGameState::SetScopeCameraAttachPoint(AUnit* unit, const Toshi::TCString& locatorName, bool flag)
{
    m_sScopeLocatorName = static_cast<const char*>(locatorName);
    m_unk114 = flag;
    if (unit)
    {
        m_oScopeUnit = unit->m_oProxy;
        m_pScopeLocator = static_cast<AActiveUnit*>(unit)->GetAnimatableObject()->GetLocatorSet()->GetLocator(locatorName);
        ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
        if (camera && camera->IsExactly(AScopeCamera::m_sClass))
        {
            static_cast<AScopeCamera*>(camera)->AttachToUnit(unit, m_sScopeLocatorName, m_unk114, false);
        }
    }
    else
    {
        m_oScopeUnit = 0;
        m_pScopeLocator = 0;
    }
}

void AMiniGameState::SetCameraType(CameraType type)
{
    if (m_eCameraType == type && m_eCameraType != 0)
    {
        UpdateCameraSettings();
        return;
    }
    m_ePreviousCameraType = m_eCameraType;
    m_eCameraType = type;
    ACameraManager* cameraManager = ACameraManager::GetCameraManager();
    ACamera* camera = cameraManager->GetActiveCamera();
    if (type != 3 && type != 2)
    {
        if (type == 1)
        {
            if (!camera->IsExactly(AMiniGameFollowCamera::m_sClass))
            {
                cameraManager->SetCameraType("AMiniGameFollowCamera");
                cameraManager->GetActiveCamera();
            }
        }
        else if (type == 4)
        {
            if (!camera->IsExactly(AFreeCamera::m_sClass))
            {
                cameraManager->SetCameraType("AFreeCamera");
                cameraManager->GetActiveCamera();
            }
        }
    }
    else if (!camera->IsExactly(AScopeCamera::m_sClass))
    {
        cameraManager->SetCameraType("AScopeCamera");
        cameraManager->GetActiveCamera();
    }
    UpdateCameraSettings();
}
