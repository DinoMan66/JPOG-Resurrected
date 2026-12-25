// AMiniSafariState: the safari mini game.
#include "AMiniSafariState.h"
#include "AUnit.h"
#include "ADefaultState.h"
#include "AMissionController.h"
#include "AMusicManager.h"
#include "AUnitStaff.h"
#include "AParkManager.h"
#include "ASelectState.h"
#include "AUnitSelection.h"
#include "TNewDelete.h"
#include "AFollowCamera.h"
#include "TMath.h"
#include "AMiniGameFollowCamera.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASteer.h"

extern AApplication g_oTheApp;
extern "C" double __cdecl fabs(double value);

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniSafariState)

bool AMiniSafariState::IsFlagged(const unsigned short& flag)
{
    return (m_usFlags & flag) != 0;
}

void AMiniSafariState::SetFlag(const unsigned short& flag, bool enable)
{
    if (enable)
    {
        m_usFlags |= flag;
    }
    else
    {
        m_usFlags &= ~flag;
    }
}

bool AMiniSafariState::IsValidTarget(AUnit* unit) const
{
    if (unit->GetUnitFlags() & 0x800)
    {
        return true;
    }
    return false;
}

void AMiniSafariState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
}

// Shooting needs both flags 0x04 and 0x10.
void AMiniSafariState::CheatEnableShootMode(const bool& enable)
{
    if (enable)
    {
        m_usFlags |= 0x14;
        return;
    }
    m_usFlags &= ~0x14;
}

void AMiniSafariState::SetCameraToReverseAngle(const Toshi::TInputInterface::EventType& event)
{
    if (event == 0 || event == 2)
    {
        GetFollowCamera()->RotationLockAsOffset(true);
        GetFollowCamera()->InputRotateRight(Toshi::TMath::PI);
    }
    else if (event == 1)
    {
        GetFollowCamera()->RotationLockAsOffset(false);
    }
}

bool __stdcall AMiniSafariState::OnAbandonMessage(AMiniSafariState* safari, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    switch (event->m_eCommand)
    {
    case 0x13:
        safari->m_usFlags &= ~0x100;
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
        break;
    case 0x12:
        safari->m_oAbandonListener.Disconnect();
        safari->ReturnToGame();
        break;
    }
    return true;
}

AMiniSafariState::AMiniSafariState(Toshi::TManagedPtr<AUnitProxy> unit)
    : AMiniGameState(unit), m_unk784(7.0f), m_unk788(-1), m_unk78C(-1), m_unk790(-1), m_unk794(-1), m_usFlags(0)
{
}

AMiniSafariState::AMiniSafariState(AUnit* unit)
    : AMiniGameState(unit), m_unk784(7.0f), m_unk788(-1), m_unk78C(-1), m_unk790(-1), m_unk794(-1), m_usFlags(0)
{
}

AMiniSafariState::~AMiniSafariState()
{
}

void AMiniSafariState::OnInsertion()
{
    m_bShowStats = true;
    AMiniGameState::OnInsertion();
    GetMessageHUD()->Init();
    GetMessageHUD()->vf16(true);
    GetMessageHUD()->SetVisible(false);
    EnableWeaponSelection(static_cast<AShootingUnitComponent::Weapon>(2), true);
    SetWeapon(static_cast<AShootingUnitComponent::Weapon>(2));
    m_aiExtraBulletsLeft[m_eWeapon] = -1;
    LoadNextRound();
    SetScopeCameraAttachPoint(GetVehicle(), sm_sCameraLocatorName, true);
    m_oJeepsLeftHud.Init();
    GetOwner();
    AMissionController* missions = AMissionController::GetInstance();
    if (!missions->IsMissionRunning() || !missions->IsMissionAction(-1))
    {
        AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(0x11), 0x80);
    }
}

void AMiniSafariState::OnActivate()
{
    m_bShowStats = true;
    m_bShowRadar = true;
    AMiniGameState::OnActivate();
    if (AParkManager::GetParkManager()->IsEmergencyMode() == true && !g_oTheApp.GetRootTask()->GetMissionController()->IsMissionRunning())
    {
        m_usFlags |= 0x1C;
    }
    SetState(STATE_USER_DRIVE_VEHICLE);
    if (!(m_usFlags & 2) && g_oTheApp.GetRootTask()->GetMissionController()->IsMissionAction(-1) == true &&
        g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSafari(-1) == true)
    {
        m_bDinoPhotoScores = false;
    }
    PushOutOfGeometry();
}

void AMiniSafariState::ReturnToGame()
{
    AUnitSelection* selection = AParkManager::GetUnitSelection();
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    AUnit* unit = GetOwner();
    ADefaultState::sm_bChangeCameraOnActivate = false;
    controller->ReturnToState(ADefaultState::m_sClass);
    selection->SetSelectedUnit(unit);
    Toshi::TManagedPtr<AUnitProxy> proxy = unit->m_oProxy;
    controller->TransferControl(new ASelectState(proxy));
    ADefaultState::sm_bChangeCameraOnActivate = true;
}

bool AMiniSafariState::IsJeepStationary()
{
    return static_cast<float>(fabs(GetVehicle()->GetSteer().GetSpeed())) <= Toshi::TMath::FLOATEPSILON;
}
