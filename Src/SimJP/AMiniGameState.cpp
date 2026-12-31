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
#include "ACamera.h"
#include "AShootingUnitComponent.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniGameState)






AMiniGameMsgHudElement* AMiniGameState::GetMessageHUD()
{
    return &m_oMessageHud;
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




void AMiniGameState::RemoveGenericDestinationTarget()
{
    m_bGenericDestinationTarget = false;
}

AUnit* AMiniGameState::GetOwner() const
{
    return m_pOwner == 0 ? 0 : m_pOwner->GetUnit();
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
    return m_oTargets.Count();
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
    return m_pShootAim == 0 ? 0 : m_pShootAim->GetUnit();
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


// The trait of the unit with this index is the radius of its collision sphere; -1 without a unit
float __stdcall AMiniGameState::GetUnitCollisionRadius(AUnit* unit)
{
    enum
    {
        TRAIT_COLLISION_RADIUS = 17         // name: from this function
    };

    if (unit == 0)
    {
        return -1.0f;
    }
    return unit->GetTrait(TRAIT_COLLISION_RADIUS);
}

bool __stdcall AMiniGameState::GetScreenBBox(const Toshi::TManagedPtr<AUnitProxy>& unit, Toshi::TGUIRectangle& rect)
{
    AUnit* pUnit = unit == 0 ? 0 : unit->m_pUnit;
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

void AMiniGameState::SetArrowTargetCurrTarget()
{
    m_iArrowTarget = 1;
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

void AMiniGameState::RemoveTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    AUnit* unit = proxy == 0 ? 0 : proxy->m_pUnit;
    if (unit)
    {
        Target* target = FindTarget(unit);
        if (target)
            target->m_iFrame = 0;
    }
}

Toshi::TEmitter<AMiniGameState, AMiniGameState::MiniGameEvent>& AMiniGameState::GetMiniGameEvent()
{
    return m_oMiniGameEmitter;
}

void AMiniGameState::SetState(State state)
{
    Imp_ClearState(m_eState);
    if (!Imp_SetState(state))
    {
        m_eState = (State)0;
    }
}

bool __stdcall AMiniGameState::OnGUIPaintHandler(AMiniGameState* state, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    return state->OnGUIPaint(screen, event);
}

bool AMiniGameState::CanShootUnit(AUnit* unit) const
{
    return IsValidTarget(unit);
}

void AMiniGameState::ClearState_Shoot()
{
    g_oApplication.GetRootTask()->GetGameController()->UseCameraManagerAsTarget(false);
}

void ACameraManager::OnActivate()
{
    if (m_pActiveCamera != 0)
    {
        m_pActiveCamera->Activate(true);
    }
    Toshi::TTask::OnActivate();
}

// The current target, unless its unit no longer counts as a valid target
AMiniGameState::Target* AMiniGameState::GetCurrentTarget()
{
    if (m_pCurrentTarget == 0)
    {
        return 0;
    }
    AUnit* unit = AUnit::GetUnitFromProxy(m_pCurrentTarget->m_oProxy);
    if (unit != 0 && !IsValidTarget(unit))
    {
        return 0;
    }
    return m_pCurrentTarget;
}

void AMiniGameState::LoadNextRound()
{
    if (!m_abBulletLoaded[m_eWeapon])
    {
        if (m_aiBulletsLeftInMag[m_eWeapon] == 0)
        {
            ReloadWeapon();
            return;
        }
        m_aiBulletsLeftInMag[m_eWeapon]--;
        m_abBulletLoaded[m_eWeapon] = true;
        SetWaitToShoot(AShootingUnitComponent::GetWeaponConstant(m_eWeapon, AShootingUnitComponent::s_caTimeToLoadRound));
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(AShootingUnitComponent::GetLoadRoundSound(m_eWeapon), 0, 1.0f);
    }
}

bool AMiniGameState::ClipArrowTargetPos(Toshi::TVector2& position, const Toshi::TVector2& centre, const Toshi::TVector2& start, const Toshi::TVector2& end)
{
    Toshi::TVector2 crossing;
    if (Toshi::TMath::LineSegmentVsLine2D(position, centre, start, end, crossing))
    {
        position = crossing;
    }
}

void AMiniGameState::SetBulletsLeftInMag(int bullets)
{
    bullets = Toshi::TMath::Min(bullets, m_aiBulletsPerMag[m_eWeapon]);
    m_aiBulletsLeftInMag[m_eWeapon] = bullets;
}
