// AMiniGameState: its states and the elements on the screen.
#include "AMiniGameState.h"
#include "AApplication.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "APhotoAlbum.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AScopeCamera.h"
#include "AUnit.h"
#include "TGUIScreen.h"
#include "AFeatureInfo.h"
#include "TSystem.h"
#include "AParkManager.h"
#include "AUnitSelection.h"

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

void AMiniGameState::OnRemoval()
{
    AFeatureInfo* featureInfo = g_oTheApp.GetRootTask()->GetFeatureInfo();
    Toshi::TPCString saveGame = Toshi::TSystem::GetCStringPool()->Get("SaveGame");
    Toshi::TPCString loadGame = Toshi::TSystem::GetCStringPool()->Get("LoadGame");
    featureInfo->SetFeatureAllowed(saveGame, m_bSaveGameAllowed);
    featureInfo->SetFeatureAllowed(loadGame, m_bLoadGameAllowed);
    m_oFeatureLock.f53a960();
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oScoreHud);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oTimeLeftHud);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oRadarHud);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oMouseHud);
    AGUISystem::GetGUISystem()->RemoveHudElement(GetMessageHUD());
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oStatsHud);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_aPhotoHuds[0]);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_aPhotoHuds[1]);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_aPhotoHuds[2]);
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_aPhotoHuds[3]);
    m_oPaintListener.Disconnect();
    AGameState::OnRemoval();
}

void AMiniGameState::OnActivate()
{
    AGameState::OnActivate();
    m_unk772 = true;
    if (m_unk771)
    {
        AParkManager::GetParkManager()->Pause(false);
        m_unk771 = false;
    }
    AGUISystem::GetGUISystem()->GetScreen()->SetPointerVisible(false);
    AParkManager::GetUnitSelection()->SetSelectionType(static_cast<AUnitSelection::UnitSelectionType>(0));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    int screenWidth = AGUISystem::GetGUISystem()->GetScreen()->GetWidth();
    // The statistics, the radar and the score stand below each other on the left
    int top = AGUISystem::SCREEN_MARGIN_TOP;
    int y = top;
    if (m_bShowStats)
    {
        m_oStatsHud.SetPosition(AGUISystem::SCREEN_MARGIN_LEFT, y);
        y += m_oStatsHud.GetHeight() + 4;
    }
    if (m_bShowRadar)
    {
        m_oRadarHud.SetPosition(AGUISystem::SCREEN_MARGIN_LEFT, y);
        y += m_oRadarHud.GetHeight() + 4;
    }
    if (m_bShowScore)
    {
        m_oScoreHud.SetPosition(AGUISystem::SCREEN_MARGIN_LEFT, y);
        y += m_oScoreHud.GetHeight() + 4;
    }
    if (m_bShowTimeLeft)
    {
        m_oTimeLeftHud.SetPosition((screenWidth + m_oTimeLeftHud.GetWidth()) / 2, top);
        m_oTimeLeftHud.GetHeight();
    }
    ShowHudElements();
    MiniGameEvent event;
    event.m_iType = 0;
    m_oMiniGameEmitter.Throw(&event);
    SetCameraType(m_ePreviousCameraType);
    Imp_SetState(m_eState);
}

void AMiniGameState::OnInsertion()
{
    AGameState::OnInsertion();
    m_unk678 = 0.0f;
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x6000A));
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 0x1000));
    m_oScoreHud.Init();
    m_oTimeLeftHud.Init();
    m_oStatsHud.Init();
    m_oRadarHud.Init();
    m_oMouseHud.Init();
    GetMessageHUD()->Init();
    for (int i = 0; i < 4; i++)
    {
        m_aPhotoHuds[i].Init();
    }
    AGUISystem::GetGUISystem()->AddHudElement(&m_oScoreHud);
    AGUISystem::GetGUISystem()->AddHudElement(&m_oTimeLeftHud);
    AGUISystem::GetGUISystem()->AddHudElement(&m_oRadarHud);
    AGUISystem::GetGUISystem()->AddHudElement(&m_oMouseHud);
    AGUISystem::GetGUISystem()->AddHudElement(GetMessageHUD());
    AGUISystem::GetGUISystem()->AddHudElement(&m_oStatsHud);
    AGUISystem::GetGUISystem()->AddHudElement(&m_aPhotoHuds[0]);
    AGUISystem::GetGUISystem()->AddHudElement(&m_aPhotoHuds[1]);
    AGUISystem::GetGUISystem()->AddHudElement(&m_aPhotoHuds[2]);
    AGUISystem::GetGUISystem()->AddHudElement(&m_aPhotoHuds[3]);
    m_oUnitSelectionHud.Init();

    // no saving and loading during a mini game
    AFeatureInfo* featureInfo = g_oTheApp.GetRootTask()->GetFeatureInfo();
    Toshi::TPCString saveGame = Toshi::TSystem::GetCStringPool()->Get("SaveGame");
    Toshi::TPCString loadGame = Toshi::TSystem::GetCStringPool()->Get("LoadGame");
    m_bSaveGameAllowed = featureInfo->IsFeatureAllowed(saveGame);
    m_bLoadGameAllowed = featureInfo->IsFeatureAllowed(loadGame);
    featureInfo->SetFeatureAllowed(saveGame, false);
    featureInfo->SetFeatureAllowed(loadGame, false);
    m_oFeatureLock.f53aae0();
    m_pPhotoAlbum = AParkManager::GetPhotoAlbum();
}

void AMiniGameState::UpdateArrow()
{
    bool visible = false;
    AUnit* unit = 0;
    if (GetCurrentTarget())
    {
        unit = GetCurrentTarget()->GetUnit();
    }
    Toshi::TVector3 position;
    if (m_eState == STATE_USER_DRIVE_VEHICLE)
    {
        if (m_iArrowTarget == 0)
        {
            visible = false;
        }
        else
        {
            switch (m_iArrowTarget)
            {
            case 1:                                 // the current target
                if (unit)
                {
                    position = unit->GetSteer().GetPosition();
                    visible = true;
                }
                break;
            case 2:
                position = m_oArrowTargetPos;
                visible = true;
                break;
            case 3:
            {
                AUnit* arrowUnit = m_oArrowTargetUnit.Get() == 0 ? 0 : m_oArrowTargetUnit.Get()->m_pUnit;
                if (arrowUnit)
                {
                    position = arrowUnit->GetSteer().GetPosition();
                    visible = true;
                }
                break;
            }
            }
            m_oArrow.f54b910(m_oUnk14C, m_oUnk140, position);
        }
    }
    m_oArrow.SetVisible(visible);
}
