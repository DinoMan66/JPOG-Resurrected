// AMiniGameState: base state of the photo, shooting and driving mini-games.
#include "AMiniGameState.h"
#include "TNewDelete.h"
#include "ACameraManager.h"
#include "AScopeCamera.h"
#include "AMiniGameFollowCamera.h"
#include "AFreeCamera.h"
#include "AParkTime.h"
#include "AUnit.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniGameState)

AMiniGameStatsHudElement* AMiniGameState::GetMiniGameStatsHud()
{
    return &m_oStatsHud;
}

AMiniGameMouseHudElement* AMiniGameState::GetMouseContextHud()
{
    return &m_oMouseHud;
}

ARadarHudElement* AMiniGameState::GetRadarHud()
{
    return &m_oRadarHud;
}

ATimeLeftHudElement* AMiniGameState::GetTimeLeftHud()
{
    return &m_oTimeLeftHud;
}

AScoreHudElement* AMiniGameState::GetScoreHud()
{
    return &m_oScoreHud;
}

AMiniGameMsgHudElement* AMiniGameState::GetMessageHUD()
{
    return &m_oMessageHud;
}

void AMiniGameState::EnableTargettingRectical(bool enable)
{
    m_bTargettingRectical = enable;
}

void AMiniGameState::SetScopeZoomScale(float scale)
{
    m_fScopeZoomScale = scale;
}

void AMiniGameState::SetExtraBulletsLeft(int bullets)
{
    m_aiExtraBulletsLeft[m_eWeapon] = bullets;
}

int AMiniGameState::GetBulletsPerMag() const
{
    return m_aiBulletsPerMag[m_eWeapon];
}

int AMiniGameState::GetExtraBulletsLeft() const
{
    return m_aiExtraBulletsLeft[m_eWeapon];
}

int AMiniGameState::GetBulletsLeftInMag() const
{
    return m_aiBulletsLeftInMag[m_eWeapon];
}

bool AMiniGameState::IsBulletLoaded() const
{
    return m_abBulletLoaded[m_eWeapon];
}

void AMiniGameState::SetExtraBulletsLeft(AShootingUnitComponent::Weapon weapon, int bullets)
{
    m_aiExtraBulletsLeft[weapon] = bullets;
}

int AMiniGameState::GetBulletsPerMag(AShootingUnitComponent::Weapon weapon) const
{
    return m_aiBulletsPerMag[weapon];
}

int AMiniGameState::GetTotalBulletsLeft() const
{
    return GetTotalBulletsLeft(m_eWeapon);
}

int AMiniGameState::GetTotalBulletsLeft(AShootingUnitComponent::Weapon weapon) const
{
    return (m_abBulletLoaded[weapon] ? 1 : 0) + m_aiBulletsLeftInMag[weapon] + m_aiExtraBulletsLeft[weapon];
}

int AMiniGameState::GetExtraBulletsLeft(AShootingUnitComponent::Weapon weapon) const
{
    return m_aiExtraBulletsLeft[weapon];
}

int AMiniGameState::GetBulletsLeftInMag(AShootingUnitComponent::Weapon weapon) const
{
    return m_aiBulletsLeftInMag[weapon];
}

void AMiniGameState::ClearChamber(AShootingUnitComponent::Weapon weapon)
{
    if (m_abBulletLoaded[weapon])
    {
        m_aiExtraBulletsLeft[weapon]++;
        m_abBulletLoaded[weapon] = false;
    }
}

bool AMiniGameState::IsBulletLoaded(AShootingUnitComponent::Weapon weapon) const
{
    return m_abBulletLoaded[weapon];
}

bool AMiniGameState::IsScenario() const
{
    return m_bScenario;
}

AMiniGameState::State AMiniGameState::GetState() const
{
    return m_eState;
}

void AMiniGameState::SetWeapon(AShootingUnitComponent::Weapon weapon)
{
    m_eWeapon = weapon;
}

void AMiniGameState::EnableWeaponSelection(AShootingUnitComponent::Weapon weapon, bool enable)
{
}

void AMiniGameState::TimePenalty(float time)
{
    m_fEndTime += -time;
}

void AMiniGameState::BonusTime(float time)
{
    m_fEndTime += time;
}

void AMiniGameState::SetEndTime(float time)
{
    m_fEndTime = time;
}

float AMiniGameState::GetEndTime() const
{
    return m_fEndTime;
}

void AMiniGameState::ScorePenalty(int score)
{
    m_iScore -= score;
}

void AMiniGameState::BonusScore(int score)
{
    m_iScore += score;
}

void AMiniGameState::SetScore(int score)
{
    m_iScore = score;
}

int AMiniGameState::GetScore() const
{
    return m_iScore;
}

void AMiniGameState::ClearState_View()
{
}

void AMiniGameState::ClearState_EndGame()
{
}

void AMiniGameState::ClearState_StartGame()
{
}

void AMiniGameState::SetState_StartGame()
{
    m_eState = static_cast<State>(4);
}

void AMiniGameState::ClearState_Camera()
{
}

void AMiniGameState::SetIsScenario(bool scenario)
{
    m_bScenario = scenario;
}

void AMiniGameState::EnableDinoPhotoScores(bool enable)
{
    m_bDinoPhotoScores = enable;
}

bool AMiniGameState::IsShooting()
{
    return m_eState == 1;
}

bool AMiniGameState::IsTakingPhoto()
{
    return m_eState == 7;
}

void AMiniGameState::RemoveGenericDestinationTarget()
{
    m_bGenericDestinationTarget = false;
}

AUnit* AMiniGameState::GetOwner() const
{
    return m_pOwner != 0 ? m_pOwner->m_pUnit : 0;
}

bool AMiniGameState::IsHintMessageShowing() const
{
    return m_fHintTime > 0.0f;
}

bool AMiniGameState::IsValidTarget(AUnit* unit) const
{
    return true;
}

AMiniGameState::Target* AMiniGameState::FindPrevNearestTarget(Target* target) const
{
    return FindDistTarget(target, false);
}

AMiniGameState::Target* AMiniGameState::FindNextNearestTarget(Target* target) const
{
    return FindDistTarget(target, true);
}

void AMiniGameState::Imp_UpdateTargets()
{
}

void AMiniGameState::SetOtherTargetDrawDist(float distance)
{
    m_fOtherTargetDrawDist = distance;
}

void AMiniGameState::SetCurrTargetDrawDist(float distance)
{
    m_fCurrTargetDrawDist = distance;
}

int AMiniGameState::NumTargets() const
{
    return m_iNumTargets;
}

float AMiniGameState::GetProxRange() const
{
    return m_fProxRange;
}

void AMiniGameState::SetProxRange(float range)
{
    m_fProxRange = range;
}

bool AMiniGameState::ShowShootAimHud(AUnit* unit)
{
    bool show = false;
    if ((unit->GetUnitFlags() & AUnit::UNITFLAG_DINOSAUR) != 0)
    {
        show = true;
    }
    return show;
}

AUnit* AMiniGameState::GetShootAimUnit()
{
    return m_pShootAim != 0 ? m_pShootAim->m_pUnit : 0;
}

void AMiniGameState::SetFollowCameraAngle_Vertical(const float& angle)
{
    m_fFollowAngleVertical = angle;
}

void AMiniGameState::SetFollowCameraAngle_Horizontal(const float& angle)
{
    m_fFollowAngleHorizontal = angle;
}

bool AMiniGameState::IsScopeZoomedIn() const
{
    return m_fScopeZoomLevel > 0.0f;
}

float AMiniGameState::GetScopeZoomLevel() const
{
    return m_fScopeZoomLevel;
}

void AMiniGameState::SetArrowTargetNone()
{
    m_iArrowTarget = 0;
}

void AMiniGameState::SetArrowTargetPos(const Toshi::TVector3& position)
{
    m_oArrowTargetPos = position;
    m_iArrowTarget = 2;
}

AShootingUnitComponent::Weapon AMiniGameState::GetWeapon() const
{
    return m_eWeapon;
}

bool AMiniGameState::IsCapturingPhoto()
{
    return m_unk734 > 0.0f ? true : false;
}

bool __stdcall AMiniGameState::GetScreenBBox(const Toshi::TManagedPtr<AUnitProxy>& unit, Toshi::TGUIRectangle& rect)
{
    AUnit* pUnit = unit != 0 ? unit->m_pUnit : 0;
    bool result = false;
    if (pUnit != 0)
    {
        result = GetScreenBBox(pUnit, rect);
    }
    return result;
}

AScopeCamera* AMiniGameState::GetScopeCamera() const
{
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    if (!camera->IsExactly(AScopeCamera::m_sClass))
    {
        return 0;
    }
    return static_cast<AScopeCamera*>(camera);
}

AMiniGameFollowCamera* AMiniGameState::GetFollowCamera() const
{
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    if (!camera->IsA(AMiniGameFollowCamera::m_sClass))
    {
        return 0;
    }
    return reinterpret_cast<AMiniGameFollowCamera*>(camera);
}

AFreeCamera* AMiniGameState::GetFreeCamera() const
{
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    if (!camera->IsA(AFreeCamera::m_sClass))
    {
        return 0;
    }
    return static_cast<AFreeCamera*>(camera);
}

float AMiniGameState::GetCurTime() const
{
    return g_850054->m_fTotalParkTime;
}

void AMiniGameState::SetTimeLeft(float time)
{
    SetEndTime(GetCurTime() + time);
}

void AMiniGameState::SetArrowTargetCurrTarget()
{
    m_iArrowTarget = 1;
}

void AMiniGameState::SetState_View()
{
    SetCameraType(static_cast<CameraType>(2));
    GetScopeCamera();
    m_eState = static_cast<State>(6);
}

void AMiniGameState::SetState_EndGame()
{
    m_eState = static_cast<State>(5);
    SetCameraType(static_cast<CameraType>(1));
}

void AMiniGameState::SetState_Camera()
{
    SetCameraType(static_cast<CameraType>(3));
    m_eState = static_cast<State>(2);
}

void AMiniGameState::SetBulletsLeftInMag(AShootingUnitComponent::Weapon weapon, int bullets)
{
    m_aiBulletsLeftInMag[weapon] = Toshi::TMath::Min(bullets, m_aiBulletsPerMag[weapon]);
}

Toshi::TObject* __stdcall AMiniGameMouseHudElement::CreateObjectInPlace(void* memory)
{
    return new (memory) AMiniGameMouseHudElement;
}

Toshi::TObject* __stdcall AMiniGameMsgHudElement::CreateObjectInPlace(void* memory)
{
    return new (memory) AMiniGameMsgHudElement;
}

void AMiniGameMsgHudElement::SetHideDelay(float delay)
{
    m_fHideDelay = delay;
}

AUnitStaff* AMiniGameState::GetVehicle() const
{
    AUnit* owner = GetOwner();
    return (owner->m_uiUnitFlags & 0x4000) ? reinterpret_cast<AUnitStaff*>(owner) : 0;
}

void AMiniGameState::RemoveTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    AUnit* unit = proxy == 0 ? 0 : proxy->m_pUnit;
    if (unit)
    {
        Target* target = FindTarget(unit);
        if (target)
            target->m_unk1C = 0;
    }
}

Toshi::TEmitter<AMiniGameState, AMiniGameState::MiniGameEvent>& AMiniGameState::GetMiniGameEvent()
{
    return m_oMiniGameEmitter;
}
