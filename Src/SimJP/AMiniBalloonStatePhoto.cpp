// AMiniBalloonState: taking photographs from the balloon.
#include "AStateClasses.h"
#include "AMiniGameState.h"
#include "ABalloonSteer.h"
#include "APhotoAlbum.h"
#include "AScopeCamera.h"
#include "AGUISystem.h"
#include "AUnit.h"
#include "ASteer.h"
#include "TNewDelete.h"

bool AMiniBalloonState::OnUpdate(float deltaTime)
{
    bool result = AMiniGameState::OnUpdate(deltaTime);
    if (m_eState == 7)
    {
        AUnit* owner = GetOwner();
        if (!owner)
        {
            RemoveSelf();
            return true;
        }
        if (static_cast<ABalloonSteer&>(owner->GetSteer()).m_eState != 9)
        {
            ReturnToSelectedState();
            return true;
        }
        UpdatePhotosLeftMessage();
        if (m_unk720)
        {
            UpdateMoneyPaidHUD(deltaTime);
        }
        if (m_pPhotoAlbum->PhotoCount() >= m_pPhotoAlbum->MaxPhotoCount())
        {
            m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        }
        else
        {
            m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x18), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        }
    }
    return result;
}

void AMiniBalloonState::OnInsertion()
{
    AMiniGameState::OnInsertion();
    GetMessageHUD()->Init();
    GetMessageHUD()->vf16(true);
    GetMessageHUD()->SetVisible(false);
    SetScopeCameraAttachPoint(GetOwner(), scm_sCameraAttachPoint, true);
    SetState(static_cast<State>(7));
}

bool AMiniBalloonState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool processed = true;
    switch (command)
    {
    case 0x18:
        TakePhoto();
        break;
    case 5:
        ReturnToSelectedState();
        break;
    default:
        processed = false;
        break;
    }
    if (!processed)
    {
        processed = AMiniGameState::ProcessCommand(command, widget);
    }
    return processed;
}

void AMiniBalloonState::ClearState_TakePhoto()
{
    AMiniGameState::ClearState_TakePhoto();
    m_oTimeLeftHud.SetVisible(false);
    GetMessageHUD()->SetVisible(false);
}

void AMiniBalloonState::SetState_TakePhoto()
{
    AMiniGameState::SetState_TakePhoto();
    m_oTimeLeftHud.SetVisible(true);
    m_oTimeLeftHud.SetPosition(AGUISystem::SCREEN_MARGIN_LEFT + 8, AGUISystem::SCREEN_MARGIN_TOP + 8);
    GetMessageHUD()->SetVisible(true);
    AScopeCamera* camera = GetScopeCamera();
    camera->SetHorizBoundAngle(sm_fHorizontalViewBooundry);
    camera->SetVertBoundAngleUp(sm_fUpperViewBooundry);
    camera->SetVertBoundAngleDown(sm_fLowerViewBooundry);
    camera->SetFacing(GetOwner()->GetSteer().GetFacingDir());
    SetCurrentTarget(0);
    SetScopeZoomScale(sm_fDefaultFOVScale);
    SetScopeZoomLevel(GetScopeZoomLevel(), false, true);
    ResetMoneyPaidHUD();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x18), static_cast<AGUICommands::eSimJPCommandEnum>(5));
}
