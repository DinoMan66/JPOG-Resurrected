// AMiniGameState: its states and the elements on the screen.
#include "AMiniGameState.h"
#include "AApplication.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "APhotoAlbum.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AScopeCamera.h"
#include "AUnit.h"
#include "TGUIScreen.h"

extern AApplication g_oTheApp;

void AMiniGameState::DeleteTargetFromList(Target* target)
{
    if (target)
    {
        m_oFreeTargets.InsertTail(m_oTargets.Remove(target));
    }
}

void AMiniGameState::SetState_TakePhoto()
{
    SetCameraType(static_cast<CameraType>(2));
    m_bUnk5A = false;
    m_unk720 = 0;
    ResetMoneyPaidHUD();
    m_eState = STATE_TAKE_PHOTO;
    m_unk734 = 0.0f;
    m_aPhotoHuds[0].SetVisible(false);
    m_aPhotoHuds[1].SetVisible(false);
    m_aPhotoHuds[2].SetVisible(false);
    m_aPhotoHuds[3].SetVisible(false);
}

void AMiniGameState::SetScopeZoomLevel(float level, bool smooth, bool keepCursor)
{
    m_unkFC = smooth;
    if (smooth == true)
    {
        m_unkF4 = 0.0f;
        m_unkEC = m_fScopeZoomLevel;
        m_unkF0 = level;
    }
    else
    {
        m_fScopeZoomLevel = level;
    }
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    if (camera->IsExactly(AScopeCamera::m_sClass))
    {
        bool zoomed = level != 0.0f;
        if (!keepCursor)
        {
            static_cast<AScopeCamera*>(camera)->LockAimCursor(zoomed);
        }
        camera->SetFieldOfView(ACamera::DEFAULT_FIELDOFVIEW / (m_fScopeZoomLevel + 1.0f) * m_fScopeZoomScale);
    }
}

void AMiniGameState::ResetMoneyPaidHUD()
{
    int y = AGUISystem::SCREEN_MARGIN_TOP + 8;
    int x = AGUISystem::GetGUISystem()->GetScreen()->GetWidth() - AGUISystem::SCREEN_MARGIN_RIGHT - GetMessageHUD()->GetWidth() - 16;
    GetMessageHUD()->SetPosition(x, y);
    GetMessageHUD()->SetVisible(m_bUnk5A);
    m_unk718 = 1.0f;
    m_unk71C = static_cast<float>(AGUISystem::SCREEN_MARGIN_TOP);
}

void AMiniGameState::UpdatePhotosLeftMessage()
{
    int photosLeft = m_pPhotoAlbum->MaxPhotoCount() - m_pPhotoAlbum->PhotoCount();
    m_oTimeLeftHud.f5b6780(static_cast<float>(photosLeft));
}

void AMiniGameState::HideHintMessage()
{
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    m_fHintTime = -1.0f;
}

bool AMiniGameState::Imp_SetState(State state)
{
    bool changed = true;
    switch (state)
    {
    case STATE_NONE:
        m_eState = STATE_NONE;
        break;
    case STATE_SHOOT:
        SetState_Shoot();
        break;
    case STATE_END_GAME:
        SetState_EndGame();
        break;
    case STATE_START_GAME:
        SetState_StartGame();
        break;
    case STATE_USER_DRIVE_VEHICLE:
        SetState_UserDriveVehicle();
        break;
    case STATE_CAMERA:
        SetState_Camera();
        break;
    case STATE_TAKE_PHOTO:
        SetState_TakePhoto();
        break;
    default:
        changed = false;
        break;
    }
    return changed;
}

bool AMiniGameState::Imp_ClearState(State state)
{
    bool changed = true;
    switch (m_eState)
    {
    case STATE_SHOOT:
        ClearState_Shoot();
        break;
    case STATE_USER_DRIVE_VEHICLE:
        ClearState_UserDriveVehicle();
        break;
    case STATE_END_GAME:
        ClearState_EndGame();
        break;
    case STATE_START_GAME:
        ClearState_StartGame();
        break;
    case STATE_CAMERA:
        ClearState_Camera();
        break;
    case STATE_TAKE_PHOTO:
        ClearState_TakePhoto();
        break;
    default:
        changed = false;
        break;
    }
    return changed;
}

void AMiniGameState::SetShootAimHudVisible(bool visible)
{
    if (!visible)
    {
        m_unk1D0 = -1.0f;
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() & ~0x100));
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() & ~0x400));
    }
    else
    {
        m_unk1D0 = 0.5f;
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 0x100));
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 0x400));
    }
}
