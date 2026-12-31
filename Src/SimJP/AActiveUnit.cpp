// AActiveUnit: state flags, script functions and simple accessors.
#include "AFlock.h"
#include "APerception.h"
#include "TCString.h"
#include "AParams.h"
#include "AUnitBehaviour.h"
#include "ALocatorSet.h"
#include "AActiveUnit.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"

extern AWallManager* g_8500a8;
#include "AUnitDinosaur.h"
#include "AUnitTerritory.h"
#include "ABehavoirSimLOD.h"
#include "ASaveData.h"
#include "AUnitTraits.h"

// Per unit type (by unit flag ID), a 40-bit mask of the unit types it plays with / prefers as prey,
// and the names of the seven drives; file statics of the original, not exported.
extern unsigned int g_cf6a40[][2];
extern unsigned int g_cf6b80[][2];
extern const char* g_83db88[];
#include "AUnitManager.h"
#include "ASteer.h"
#include "AAnimatableObject.h"
#include "ACreatureSteer.h"
#include "AUnitHelicopter.h"
#include "ABuildingSteer.h"
#include "AParam.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AActiveUnit)


bool AActiveUnit::CanRampage() const
{
    if ((m_uiActiveFlags & 0x20) != 0)
    {
        return true;
    }
    return false;
}

bool AActiveUnit::IsRampaging() const
{
    if ((m_uiActiveFlags & 0x1000000) != 0)
    {
        return true;
    }
    return false;
}

bool AActiveUnit::WantThreatScale() const
{
    if ((m_uiActiveFlags & 0x10000) != 0)
    {
        return true;
    }
    return false;
}



void AActiveUnit::SetNoAttackEnable(bool enable)
{
    if (enable == true)
    {
        m_uiActiveFlags |= 0x40;
    }
    else
    {
        m_uiActiveFlags &= ~0x40;
    }
}

void AActiveUnit::SetDisplayPanic(bool panic)
{
    if (panic == true)
    {
        m_uiActiveFlags |= 0x40000000;
    }
    else
    {
        m_uiActiveFlags &= ~0x40000000;
    }
}

void AActiveUnit::SetDisallowRestState(bool disallow)
{
    if (disallow)
    {
        m_uiActiveFlags |= 0x200000;
    }
    else
    {
        m_uiActiveFlags &= ~0x200000;
    }
}

void AActiveUnit::SetDefendTerritory(bool defend)
{
    if (defend)
    {
        m_uiActiveFlags |= 0x400;
    }
    else
    {
        m_uiActiveFlags &= ~0x400;
    }
}

void AActiveUnit::SetTerritoryUpdateNeeded(bool needed)
{
    if (needed)
    {
        m_uiActiveFlags |= 0x200;
    }
    else
    {
        m_uiActiveFlags &= ~0x200;
    }
}

void AActiveUnit::SetMachineLocked(bool locked)
{
    if (locked == true)
    {
        m_uiActiveFlags |= 0x2;
    }
    else
    {
        m_uiActiveFlags &= ~0x2;
    }
}

bool AActiveUnit::IsLatchedOn()
{
    if (m_iSteerEffect == 1 || m_iSteerEffect == 2 || m_iSteerEffect == 3 || m_iSteerEffect == 9)
    {
        return true;
    }
    return false;
}

bool AActiveUnit::IsSerialiseable()
{
    if (m_iSteerEffect != 4)
    {
        return true;
    }
    return false;
}

bool AActiveUnit::WantFlockImpulse() const
{
    if ((m_uiActiveFlags & 0x80) != 0)
    {
        return false;
    }
    return true;
}

void AActiveUnit::SetFlock(AFlock* flock)
{
    if (flock == 0)
    {
        m_uiActiveFlags &= ~0x4000;
    }
    m_pFlock = flock;
}

AUnit* AActiveUnit::GetTargetedUnit()
{
    return m_oTargetedUnit.Get() == 0 ? 0 : m_oTargetedUnit.Get()->GetUnit();
}

bool AActiveUnit::IsEdible() const
{
    if (IsUnitDead() == true && (m_uiActiveFlags & 0x20000) == 0)
    {
        return true;
    }
    return false;
}

bool AActiveUnit::IsFlockAlpha() const
{
    if (m_pFlock == 0)
    {
        return false;
    }
    return m_pFlock->GetAlphaUnit() == this ? true : false;
}

bool AActiveUnit::EatUnit(float amount)
{
    return (m_uiActiveFlags & 0x40000) != 0 && UpdateDecay(amount);
}

void AActiveUnit::ForceDriveRefresh()
{
    if (m_pDriveManager)
    {
        m_pDriveManager->ForceRefresh();
    }
}


const bool AActiveUnit::IsCommandListEmpty() const
{
    return m_oDirectives.IsEmpty();
}



bool AActiveUnit::IsEnraged() const
{
    return false;
}

bool AActiveUnit::CanBeSquashed()
{
    return true;
}

void AActiveUnit::SetRadius(float)
{
}

void AActiveUnit::SetMass(float)
{
}

void AActiveUnit::SetStuckFlag(bool)
{
}

AFlock* AActiveUnit::GetFlock() const
{
    return m_pFlock;
}



APerception* AActiveUnit::GetPerception() const
{
    return m_pPerception;
}


void AActiveUnit::SetTargetPosition(const Toshi::TVector3& position)
{
    m_oTargetPosition = position;
}

const char* AActiveUnit::GetVarName(unsigned int var) const
{
    return m_szVarNames[var];
}

void AActiveUnit::SetVar(unsigned int var, float value)
{
    m_afVar[var] = value;
}

const float AActiveUnit::GetVar(unsigned int var) const
{
    return m_afVar[var];
}

bool AActiveUnit::SetKillCause(const Toshi::TCString&)
{
    return false;
}

bool AActiveUnit::SetKillCause(unsigned int)
{
    return false;
}

bool AActiveUnit::CanMusterAngryAttack() const
{
    return false;
}

bool AActiveUnit::WantKilledEvent() const
{
    return false;
}

int AActiveUnit::GetNumTraits() const
{
    return 0x21;
}

void AActiveUnit::SetNoAttackFlags(unsigned int flags)
{
    m_uiNoAttackFlags = flags;
}

bool AActiveUnit::PhotoFlashUnit()
{
    return true;
}

bool AActiveUnit::SetFenceShot(const Toshi::TVector3&)
{
    return false;
}

float AActiveUnit::GetVisibility() const
{
    return m_fVisibility;
}

void AActiveUnit::GetSceneGraphType(bool& isAnimated, int& type)
{
    isAnimated = true;
    type = 1;
}

void AActiveUnit::Imp_UpdateAesthetics(float deltaTime)
{
    AVisibleUnit::Imp_UpdateAesthetics(deltaTime);
}

bool AActiveUnit::Imp_UpdateMovement(float)
{
    return AVisibleUnit::Imp_UpdateMovement(m_unkB4);
}

void AActiveUnit::OnLoadBehaviour()
{
}

bool __stdcall AActiveUnit::AnyUnitCompare(const AUnit&, const AUnit&, const AUnit*, bool&)
{
    return true;
}

AParam AActiveUnit::IsListEmpty(ADirectivesList& list, const AParams&)
{
    return AParam(list.IsEmpty());
}

AParam AActiveUnit::DeleteCurrent(ADirectivesList& list, const AParams&)
{
    list.DeleteDirective();
    return AParam();
}

AParam AActiveUnit::IsCommandListEmpty(const AParams& params)
{
    return IsListEmpty(m_oDirectives, params);
}


AParam AActiveUnit::SetIconType(const AParams&)
{
    return AParam(true);
}

AParam AActiveUnit::StopDecay(const AParams&)
{
    return AParam(true);
}

AParam AActiveUnit::CanSneeze(const AParams&)
{
    return AParam(true);
}

AParam AActiveUnit::AddKillExperience(const AParams&)
{
    return AParam(true);
}

AParam AActiveUnit::Assert(const AParams&)
{
    return AParam(true);
}

AParam AActiveUnit::HasBumbleFoot(const AParams&)
{
    return AParam(false);
}

AParam AActiveUnit::HasTickInfestation(const AParams&)
{
    return AParam(false);
}

AParam AActiveUnit::CanAmbush(const AParams&)
{
    return AParam(false);
}

AParam AActiveUnit::CanPerformFatality(const AParams&)
{
    return AParam(false);
}

AParam AActiveUnit::SetFatalityAnims(const AParams&)
{
    return AParam(false);
}

AParam AActiveUnit::CanRamTarget(const AParams&)
{
    return AParam(false);
}

AParam AActiveUnit::SetMusterSteering(const AParams&)
{
    return AParam(0);
}

AParam AActiveUnit::PlayRandomIdleAnim(const AParams&)
{
    return AParam();
}

AParam AActiveUnit::PlayHungryAnim(const AParams&)
{
    return AParam();
}

AParam AActiveUnit::PlayPreHuntAnim(const AParams&)
{
    return AParam();
}

AParam AActiveUnit::GetRand(const AParams&)
{
    return AParam(m_iRand);
}

AParam AActiveUnit::IsDead(const AParams&)
{
    return AParam(IsUnitDead());
}

AParam AActiveUnit::HasTarget(const AParams&)
{
    return AParam(HasTarget());
}

AParam AActiveUnit::IsTerritorial(const AParams&)
{
    return AParam(IsTerritorial());
}

AParam AActiveUnit::IsDefendTerritory(const AParams&)
{
    return AParam(IsDefendTerritory());
}

AParam AActiveUnit::IsTerritoryUpdateNeeded(const AParams&)
{
    return AParam(IsTerritoryUpdateNeeded());
}

AParam AActiveUnit::IsTargetTerritoryBhvrLocked(const AParams&)
{
    return AParam(IsTerritorialLocked());
}

AParam AActiveUnit::HasSteerEffect(const AParams&)
{
    return AParam(HasSteerEffectInternal());
}

AParam AActiveUnit::DisallowRestState(const AParams&)
{
    return AParam((m_uiActiveFlags & 0x200000) != 0);
}

AParam AActiveUnit::IsInFlock(const AParams&)
{
    return AParam(GetFlock() != 0);
}

AParam AActiveUnit::IsDeadPoseLocked(const AParams&)
{
    return AParam((m_uiActiveFlags & 0x1) != 0 ? true : false);
}

AParam AActiveUnit::WantDeadCollision(const AParams&)
{
    return AParam((m_uiUnitFlags & 0x10000000) != 0 ? true : false);
}

AParam AActiveUnit::ClearFlockTarget(const AParams&)
{
    AFlock* flock = GetFlock();
    if (flock)
    {
        flock->ClearFlockTarget();
    }
    return AParam(true);
}

AParam AActiveUnit::StopAllRandomAnimations(const AParams&)
{
    m_pAnimatableObject->m_pRandomAnimations->Clear();
    return AParam(true);
}

AParam AActiveUnit::UpdateTerritoryAesthetics(const AParams&)
{
    m_pTerritory->UpdateTerritory();
    return AParam(true);
}

AParam AActiveUnit::StopAllLoopingSounds(const AParams&)
{
    StopAllLoopSounds();
    return AParam(true);
}

AParam AActiveUnit::IsFenceShot(const AParams&)
{
    return AParam((m_uiActiveFlags & 0x8000) ? true : false);
}

AParam AActiveUnit::IsMusterAngry(const AParams&)
{
    return AParam((m_uiActiveFlags & 0x400000) ? true : false);
}

AParam AActiveUnit::IsMusterAngryAttack(const AParams&)
{
    return AParam((m_uiActiveFlags & 0x800000) ? true : false);
}

AParam AActiveUnit::SetSick(const AParams& params)
{
    return AParam(SetSick(params.GetParam(0).GetBool()));
}

AParam AActiveUnit::SetDefenseRoar(const AParams& params)
{
    return AParam(SetDefenseRoar(params.GetParam(0).GetBool()));
}

AParam AActiveUnit::IsTargetLatchedOn(const AParams&)
{
    return AParam(m_pAnimatableObject->GetLocatorSet()->AreAnyLocatorsLocked());
}

AParam AActiveUnit::IsAutoMovementBlendOn(const AParams&)
{
    return AParam(m_pAnimatableObject->IsAutoMovementBlendOn());
}

AParam AActiveUnit::LeaveFlock(const AParams&)
{
    LeaveFlock();
    return AParam(true);
}

AParam AActiveUnit::LookEnd(const AParams&)
{
    if (m_pAnimatableObject != 0)
    {
        m_pAnimatableObject->SeekEnd();
    }
    return AParam(true);
}

AParam AActiveUnit::StopLook(const AParams&)
{
    m_pAnimatableObject->SeekEnd();
    m_pBehaviour->ClearLookFSM();
    return AParam(true);
}

AParam AActiveUnit::DestroyMyself(const AParams&)
{
    return AParam(DestroyUnit(this));
}

AParam AActiveUnit::AcquireTarget(const AParams& params)
{
    return AParam(AcquireTarget(params.GetParam(0).GetString(), 0, m_oTargetedUnit));
}

AParam AActiveUnit::AcquireLatchTarget(const AParams& params)
{
    return AParam(AcquireTarget(params.GetParam(0).GetString(), LatchUnitCompare, m_oTargetedUnit));
}

AParam AActiveUnit::AcquireClosestUnit(const AParams&)
{
    return AParam(AcquireTarget(AnyUnitCompare, m_oTargetedUnit));
}

AParam AActiveUnit::AcquireClosestLookTarget(const AParams&)
{
    return AParam(AcquireTarget(AnyAliveUnitCompare, m_unkD0));
}

AParam AActiveUnit::CreateKnockMusterZone(const AParams& params)
{
    return AParam(CreateKnockMusterZone(params.GetParam(1).GetBool(), 0));
}

AParam AActiveUnit::GetVariable(const AParams& params)
{
    return AParam(m_afVar[GetVarIndex(params.GetParam(0).GetString())]);
}

AParam AActiveUnit::InitFlockAway(const AParams&)
{
    if (!IsAwayFromFlock(1.0f))
    {
        m_unk174 = 0;
    }
    return AParam(true);
}

AParam AActiveUnit::CanGetUp(const AParams&)
{
    if ((m_uiActiveFlags & 0x1000020) == 0x1000000)
    {
        return AParam(false);
    }
    return AParam(true);
}

AParam AActiveUnit::IsAttached(const AParams&)
{
    if (m_iSteerEffect == 2)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::FlockHasTarget(const AParams&)
{
    AFlock* flock = GetFlock();
    if (flock != 0 && flock->GetFlockTarget() != 0)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::GetFlockHungerNeed(const AParams&)
{
    AFlock* flock = GetFlock();
    if (flock != 0)
    {
        return AParam(flock->GetFlockNeed(1));
    }
    return AParam(false);
}

AParam AActiveUnit::IsIdleLocked(const AParams&)
{
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->IsStationaryLockActive());
    }
    return AParam(false);
}

AParam AActiveUnit::SetVisibility(const AParams& params)
{
    m_fVisibility = params.GetParam(0).GetFloat();
    return AParam(true);
}

AParam AActiveUnit::SetMass(const AParams& params)
{
    SetMass(params.GetParam(0).GetFloat());
    return AParam(true);
}

AParam AActiveUnit::SetSpeedModifier(const AParams& params)
{
    return AParam(SetSpeedModifierInternal(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::SetSpeedModifierWalk(const AParams& params)
{
    return AParam(SetSpeedModifierWalkInternal(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::IsAwayFromFlock(const AParams& params)
{
    return AParam(IsAwayFromFlock(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::IsUnitInsideTerritory(const AParams& params)
{
    return AParam(IsUnitInsideTerritory(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::SeekRandomPointInsideTerritory(const AParams& params)
{
    return AParam(SeekRandomPointInsideTerritory(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::LockMachine(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_uiActiveFlags &= ~0x2;
    }
    else
    {
        m_uiActiveFlags |= 0x2;
    }
    return AParam(true);
}

AParam AActiveUnit::LockTerritoryBhvr(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_uiActiveFlags &= ~0x8;
    }
    else
    {
        m_uiActiveFlags |= 0x8;
    }
    return AParam(true);
}

AParam AActiveUnit::SetTerritoryScriptRunning(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_uiActiveFlags &= ~0x10;
    }
    else
    {
        m_uiActiveFlags |= 0x10;
    }
    return AParam(true);
}

AParam AActiveUnit::SetFlockImpulse(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_uiActiveFlags |= 0x80;
    }
    else
    {
        m_uiActiveFlags &= ~0x80;
    }
    return AParam(true);
}

AParam AActiveUnit::SetUpdateTargetKillsFlag(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_uiActiveFlags &= ~0x80000000;
    }
    else
    {
        m_uiActiveFlags |= 0x80000000;
    }
    return AParam(true);
}

AParam AActiveUnit::SetDefendTerritory(const AParams& params)
{
    if (params.GetParam(0).GetBool())
    {
        m_uiActiveFlags |= 0x400;
    }
    else
    {
        m_uiActiveFlags &= ~0x400;
    }
    return AParam(true);
}

AParam AActiveUnit::SetTerritoryUpdateNeeded(const AParams& params)
{
    if (params.GetParam(0).GetBool())
    {
        m_uiActiveFlags |= 0x200;
    }
    else
    {
        m_uiActiveFlags &= ~0x200;
    }
    return AParam(true);
}

AParam AActiveUnit::IsTargetDinosaur(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target != 0)
    {
        return AParam(target->IsDinosaur());
    }
    return AParam(false);
}

AParam AActiveUnit::CanAttackTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target != 0 && !target->IsHelicopter() && !target->IsBuilding() && !target->IsVehicle() && !target->IsWall())
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::GetPassedParamTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->GetPassedParam(params);
}

AParam AActiveUnit::PlayAnimLinkedTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->PlayAnimLinked(params);
}

AParam AActiveUnit::PlayAnimLoopingTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->PlayAnimLooping(params);
}

AParam AActiveUnit::SendParkEventTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->SendParkEvent(params);
}

AParam AActiveUnit::StopAnimStateTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->StopAnimState(params);
}

AParam AActiveUnit::StopAnimTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->StopAnim(params);
}

AParam AActiveUnit::StopLookTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->StopLook(params);
}

AParam AActiveUnit::UpdateDeltaVariableTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->UpdateDeltaVariable(params);
}

AParam AActiveUnit::AcquireClosestAliveUnit(const AParams&)
{
    if ((m_uiActiveFlags & 0x40) != 0)
    {
        return AParam(AcquireTarget(DiffNoAttackTypeUnitCompare, m_oTargetedUnit));
    }
    return AParam(AcquireTarget(AnyAliveUnitCompare, m_oTargetedUnit));
}

AParam AActiveUnit::SetVariable(const AParams& params)
{
    float value = params.GetParam(1).GetFloat();
    int var = GetVarIndex(params.GetParam(0).GetString());
    if (var >= 0)
    {
        m_afVar[var] = value;
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::CanFlock(const AParams&)
{
    if (GetTrait(0x2c) > 0.0f)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IAmLarge(const AParams&)
{
    if (GetTrait(6) >= 12.0f)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IAmSmall(const AParams&)
{
    if (GetTrait(6) <= 5.0f)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::StopAllUserAnimations(const AParams& params)
{
    if (m_pAnimatableObject != 0)
    {
        bool value = false;
        if (params.NumParams() == 1)
        {
            value = params.GetParam(0).GetBool();
        }
        return AParam(m_pAnimatableObject->StopAllUserAnimations(value));
    }
    return AParam(false);
}

AParam AActiveUnit::SetAutoMovementBlend(const AParams& params)
{
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->SetAutoMovementBlending(params.GetParam(0).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::IsAnimStatePlaying(const AParams& params)
{
    bool value = params.NumParams() == 2 ? params.GetParam(1).GetBool() : false;
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), value));
    }
    return AParam(false);
}

AParam AActiveUnit::AnimStateFinished(const AParams& params)
{
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->GetNotificationAuto(f4a6600(params.GetParam(0).GetString())));
    }
    return AParam(true);
}

AParam AActiveUnit::StopAnimState(const AParams& params)
{
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->StopAnimState(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()))));
    }
    return AParam(false);
}

AParam AActiveUnit::SetSeekAnim(const AParams& params)
{
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->SeekSetAnim(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()))));
    }
    return AParam(false);
}

AParam AActiveUnit::SetLookSpeed(const AParams& params)
{
    AAnimatableObject* animatableObject = m_pAnimatableObject;
    return AParam(animatableObject->SetSeekSpeed(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::IsRandomLookTimerUp(const AParams&)
{
    return AParam(m_oLookTimer.IsTimerUp());
}

AParam AActiveUnit::HasArrived(const AParams&)
{
    if (m_pSteer != 0)
    {
        return AParam(m_pSteer->HasArrived());
    }
    return AParam(true);
}

AParam AActiveUnit::SetStandStill(const AParams&)
{
    if (m_pSteer != 0)
    {
        return AParam(m_pSteer->Command_StandStill());
    }
    return AParam(false);
}

AParam AActiveUnit::SetWander(const AParams&)
{
    if (m_pSteer != 0)
    {
        return AParam(m_pSteer->Command_WanderPathfindingSpecific());
    }
    return AParam(false);
}

AParam AActiveUnit::SeekWaterPoint(const AParams&)
{
    if (m_pSteer != 0)
    {
        return AParam(m_pSteer->Command_SetTargetPoint(m_oTargetPosition, 0));
    }
    return AParam(false);
}

AParam AActiveUnit::SeekSetDirection(const AParams&)
{
    return AParam(m_pSteer->Command_FaceDirection(m_oTargetPosition));
}

AParam AActiveUnit::SeekSetPosition(const AParams&)
{
    return AParam(m_pSteer->Command_SetTargetPoint(m_oTargetPosition, 0));
}

AParam AActiveUnit::SeekTowardsFlock(const AParams&)
{
    if (m_pFlock != 0 && m_pSteer != 0)
    {
        return AParam(m_pSteer->Command_SetTargetPoint(m_pFlock->GetCentreMass(), 0));
    }
    return AParam(false);
}

AParam AActiveUnit::DeleteAllCommands(const AParams& params)
{
    if (m_pDriveManager != 0)
    {
        m_pDriveManager->ForceRefresh();
    }
    return DeleteAll(m_oDirectives, params);
}

AParam AActiveUnit::GetRampageTime(const AParams&)
{
    if (IsDinosaur())
    {
        return AParam(static_cast<AUnitDinosaur*>(this)->GetRampageTime());
    }
    return AParam(0.0f);
}

AParam AActiveUnit::StopLoopingSound(const AParams& params)
{
    return AParam(StopLoopSound(params.GetParam(0).GetInt32()));
}

AParam AActiveUnit::ClearMusterTarget(const AParams&)
{
    m_oMusterTarget = 0;
    return AParam(true);
}

AParam AActiveUnit::IsInBuilding(const AParams&)
{
    if (m_pSteer->IsA(ABuildingSteer::m_sClass))
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::RemoveTargetFromPerception(const AParams&)
{
    if (!m_oTargetedUnit.Get()->m_pUnit)
    {
        return AParam(false);
    }
    return AParam(true);
}

AParam AActiveUnit::IsTargetHelicopter(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target)
    {
        return AParam(target->IsA(AUnitHelicopter::m_sClass));
    }
    return AParam(false);
}

AParam AActiveUnit::SetKillCause(const AParams& params)
{
    return AParam(SetKillCause(params.GetParam(0).GetString()));
}

AParam AActiveUnit::SendEnclosureEvent(const AParams& params)
{
    return SendEnclosureEvent(params.GetParam(0).GetString());
}

AParam AActiveUnit::DeleteAll(ADirectivesList& list, const AParams&)
{
    while (!list.IsEmpty())
    {
        list.DeleteDirective();
    }
    return AParam();
}

AParam AActiveUnit::SetFlockTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    AFlock* flock = GetFlock();
    if (flock && target)
    {
        flock->SetFlockTarget(target->GetUID());
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::SetStandStillTarget(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target == 0)
    {
        return AParam(false);
    }
    return AParam(target->GetSteerPointer()->Command_StandStill());
}

AParam AActiveUnit::SetSpeedDirect(const AParams& params)
{
    if (m_pSteer)
    {
        m_pSteer->SetSpeed(params.GetParam(0).GetFloat());
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::ClearTarget(const AParams&)
{
    if (m_pSteer)
    {
        m_oTargetedUnit = 0;
        m_pSteer->ClearTarget();
    }
    return AParam(false);
}

AParam AActiveUnit::IsHumanWaitingToDie(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target == 0)
    {
        return AParam(false);
    }
    return AParam(target->IsUnitWaitingToDie());
}

AParam AActiveUnit::IsHumanAttached(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target == 0)
    {
        return AParam(false);
    }
    return AParam(target->IsUnitAttached());
}

AParam AActiveUnit::IsTargetSameSpecies(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target == 0)
    {
        return AParam(false);
    }
    return AParam(m_pTypeInfo == target->GetTypeInfo());
}

AParam AActiveUnit::IsTargetDead(const AParams&)
{
    if (m_oTargetedUnit.Get())
    {
        AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
        if (target)
        {
            return AParam(target->IsUnitDead());
        }
    }
    return AParam(true);
}

AParam AActiveUnit::IsAnimLoaded(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->IsAnimLoaded(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString()));
    }
    return AParam(false);
}

AParam AActiveUnit::StopAnim(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->StopAnimExplicit(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString()));
    }
    return AParam(false);
}

AParam AActiveUnit::StopAnimInstant(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->StopAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString()));
    }
    return AParam(false);
}

AParam AActiveUnit::SetAutoLinkAnimOff(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->SetAutoLinkOff(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::SetLockLastPose(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::IsRandomAnimLoaded(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        unsigned int id;
        return AParam(m_pAnimatableObject->GetRandomAnimationID(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), id));
    }
    return AParam(false);
}

AParam AActiveUnit::PlayAnimParamTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsActiveUnit() == true)
    {
        AParam result = static_cast<AActiveUnit*>(target)->PlayAnimParam(params);
        return result;
    }
    return AParam(false);
}

AParam AActiveUnit::SetInterpolation(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_iSteerEffect = 0;
        GetSteerPointer()->StopSteeringEffect();
    }
    else
    {
        m_iSteerEffect = 6;
        GetSteerPointer()->StartSteeringEffect();
    }
    return AParam(true);
}

AParam AActiveUnit::InitStressHealthDecr(const AParams&)
{
    if (IsDinosaur())
    {
        float time = m_pfTraits[0];
        static_cast<AUnitDinosaur*>(this)->SetMaxRampageTime(time);
        return AParam(static_cast<AUnitDinosaur*>(this)->SetRampageTime(time));
    }
    return AParam(false);
}

AParam AActiveUnit::IsAnimPlaying(const AParams& params)
{
    bool looping = params.NumParams() == 3 ? params.GetParam(2).GetBool() : false;
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), looping));
    }
    return AParam(false);
}

AParam AActiveUnit::StopAnimLinked(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        return AParam(m_pAnimatableObject->StopAnimLinked(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetString(), params.GetParam(3).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::SetWalkBackMode(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        if (params.GetParam(0).GetBool() == true)
        {
            m_pAnimatableObject->SetMoveMode(false);
        }
        m_pAnimatableObject->SetFacingLock(params.GetParam(0).GetBool());
        return AParam(m_pAnimatableObject->SetMoveWalkBack(params.GetParam(0).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::SetTargetHurt(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target == 0)
    {
        return AParam(false);
    }
    if (target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->SetHurt(params);
}

AParam AActiveUnit::SetVehicleInterpolation(const AParams& params)
{
    if (params.GetParam(0).GetBool() == true)
    {
        m_iSteerEffect = 7;
        m_unk154.y = params.GetParam(1).GetFloat();
        m_pSteer->StartSteeringEffect();
    }
    else
    {
        m_iSteerEffect = 0;
        m_pSteer->StopSteeringEffect();
    }
    return AParam(true);
}

AParam AActiveUnit::UpdateTargetKills(const AParams&)
{
    if (m_uiActiveFlags & 0x80000000)
    {
        if (IsUnitDead() == true)
        {
            AUnit* target = GetTargetedUnit();
            if (target && target->IsDinosaur() == true)
            {
                static_cast<AUnitDinosaur*>(target)->AddKillExpScore(1, 0.0f, false);
            }
        }
        m_uiActiveFlags &= ~0x80000000;
    }
    return AParam(true);
}

AParam AActiveUnit::DestroyTargetUnit(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target)
    {
        m_pSteer->ClearTarget();
        m_oTargetedUnit = 0;
        DestroyUnit(target);
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IsTargetEdible(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target)
    {
        if (target->IsActiveUnit() == true)
        {
            return AParam(static_cast<AActiveUnit*>(target)->IsEdible());
        }
        return AParam(target->IsUnitDead());
    }
    return AParam(false);
}

AParam AActiveUnit::SetAvoidanceSteer(const AParams& params)
{
    if (m_pSteer && m_pSteer->IsA(ACreatureSteer::m_sClass) == true)
    {
        ACreatureSteer* steer = static_cast<ACreatureSteer*>(m_pSteer);
        steer->SetNoAvoidanceSteer(!params.GetParam(0).GetBool());
    }
    return AParam(true);
}

AParam AActiveUnit::SetAvoidanceWorld(const AParams& params)
{
    if (m_pSteer && m_pSteer->IsA(ACreatureSteer::m_sClass) == true)
    {
        ACreatureSteer* steer = static_cast<ACreatureSteer*>(m_pSteer);
        steer->SetNoAvoidanceWorld(!params.GetParam(0).GetBool());
    }
    return AParam(true);
}


bool AActiveUnit::IsFenceElectrified(AUnit* unit)
{
    AWallUnitNode* wall = g_8500a8->GetWall(unit);
    if (wall)
        return (wall->m_uiFlags & 0x100) != 0;
    return false;
}

bool AActiveUnit::IsHumanUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* ignore, bool& result)
{
    bool isHuman = (other.GetUnitFlags() & 0x1000) ? true : false;
    if (isHuman == true)
        return true;
    return false;
}

inline bool AActiveUnit::IsHurt() const
{
    if ((m_uiActiveFlags & 0x100) != 0)
    {
        return true;
    }
    return false;
}

static const Toshi::TCString s_sHurtAnim0("rcl");    // name: guess (SetHurt's first anim param)
static const Toshi::TCString s_sHurtAnim1("lt");     // name: guess (SetHurt's second anim param)

AParam AActiveUnit::SetHurt(const AParams& params)
{
    if (params.GetParam(0).GetBool() == false)
    {
        m_uiActiveFlags &= ~0x100;
        return AParam(true);
    }
    if (IsUnitDead() == true || IsLatchedOn() == true)
    {
        m_uiActiveFlags &= ~0x100;
        return AParam(false);
    }
    if (m_pAnimatableObject->IsAutoMovementBlendOn() == false || m_pAnimatableObject->IsStationaryLockActive() == true)
    {
        return AParam(false);
    }
    if (m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x30), false) == false)
    {
        AParams anim;
        anim.SetNumParams(3);
        anim.SetParam(0, AParam(s_sHurtAnim0));
        anim.SetParam(1, AParam(s_sHurtAnim1));
        anim.SetParam(2, AParam(false));
        PlayAnim(anim);
    }
    if (IsMachineLocked() == true)
    {
        return AParam(false);
    }
    if (IsHurt() == true)
    {
        return AParam(true);
    }
    bool beacon = true;
    if (params.NumParams() == 3)
    {
        beacon = params.GetParam(2).GetBool();
    }
    if (beacon == true)
    {
        Toshi::TVector3 position = m_pSteer->GetPosition();
        position.y += 1.0f;
        AUnit* unit = m_pUnitManager->CreateUnit("ainvbeac", position, Toshi::TVector3::VEC_POSX);
        unit->SetSize(0.05f);
    }
    m_uiActiveFlags |= 0x100;
    return AParam(true);
}

bool AActiveUnit::HasMusterTarget() const
{
    if (m_oMusterTarget.Get() == 0 || m_oMusterTarget.Get()->m_pUnit == 0)
    {
        return false;
    }
    return true;
}

bool AActiveUnit::IsAttackableBuilding(const AUnit& unit, const AUnit& other, const AUnit* ignore, bool& result)
{
    bool isBuilding = (other.GetUnitFlags() & 0x2000) ? true : false;
    if (isBuilding == true)
        return true;
    return false;
}

void AVisibleUnit::SetAnimatableTranslateDirect(const Toshi::TVector3& translation)
{
    if (m_pAnimatableObject)
        m_pAnimatableObject->SetTranslateDirect(translation);
    AUnit::SetAnimatableTranslateDirect(translation);
}

void AActiveUnit::InitialiseUnit(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    AUnit::InitialiseUnit(position, direction);
    if (m_pTerritory)
    {
        // trait 0x21 weights the start position as a territory factor
        m_pTerritory->AddTerritoryFactor(static_cast<AUnitTerritory::TERRITORY_FACTORS>(3), position, GetTrait(0x21), *this);
    }
}

bool AActiveUnit::SetDefenseRoar(bool enable)
{
    if (enable)
    {
        m_uiActiveFlags |= 0x4000000;
    }
    else
    {
        m_unkD8 = 0;
        m_uiActiveFlags &= ~0x4000000;
    }
    return true;
}

bool AActiveUnit::SetSick(bool sick)
{
    if (m_pAnimatableObject)
    {
        // report the unit falling sick once, as it starts limping
        if (!m_pAnimatableObject->IsMoveInjured() && sick == true)
        {
            SendParkEventInternal(3);
        }
        return m_pAnimatableObject->SetMoveInjured(sick);
    }
    return false;
}

bool AActiveUnit::DestroyUnit(AUnit* unit)
{
    unit->GetSteerPointer()->ClearTarget();
    if (unit->IsA(AVisibleUnit::m_sClass))
    {
        AVisibleUnit* visibleUnit = static_cast<AVisibleUnit*>(unit);
        visibleUnit->SetHashing(false);
        visibleUnit->SetControl(false);
        visibleUnit->SetMovement(false);
        visibleUnit->SetAesthetics(false);
        m_pUnitManager->DestroyUnit(unit);
    }
    return true;
}

bool AActiveUnit::IsTerritoryAllowed() const
{
    if (IsDinosaur() == true && !static_cast<const AUnitDinosaur*>(this)->IsCarnivore())
    {
        // drives 5, 6 and 8 keep a herbivore out of its territory
        unsigned char drive = GetCurrentDrive();
        if (drive == 5 || drive == 6 || drive == 8)
        {
            return false;
        }
    }
    return true;
}

bool __stdcall AActiveUnit::AnyAliveUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& stop)
{
    if (other.IsUnitDead() == true || other.IsBuilding() == true || other.IsHelicopter() == true)
    {
        return false;
    }
    return true;
}

bool __stdcall AActiveUnit::IsCannibalFoodTargetCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& stop)
{
    // same species, and var 0 nearly used up
    if (unit.IsSameSpecies(other) == true && unit.GetVar(0) < 0.1f)
    {
        return true;
    }
    return false;
}

int AActiveUnit::GetTraitIndex(const Toshi::TCString& name)
{
    for (int i = 0; i < 14; i++)
    {
        if (name.CompareNoCase(AUnitTraits::GetTraitStringDirect(static_cast<ETRAIT_TYPES>(2), i), -1) == 0)
        {
            return i;
        }
    }
    return AVisibleUnit::GetTraitIndex(name);
}

int AActiveUnit::GetDriveRateIndex(const Toshi::TCString& name)
{
    for (int i = 0; i < 7; i++)
    {
        if (name.CompareNoCase(g_83db88[i], -1) == 0)
        {
            return i;
        }
    }
    return -1;
}

bool AActiveUnit::IsPlaymate(unsigned short type) const
{
    if (type < 40)
    {
        if ((g_cf6a40[GetUnitFlagID()][type / 32] & (1 << (type & 31))) != 0)
        {
            return true;
        }
    }
    return false;
}

bool AActiveUnit::IsPreferredPrey(unsigned short type) const
{
    if (type < 40)
    {
        if ((g_cf6b80[GetUnitFlagID()][type / 32] & (1 << (type & 31))) != 0)
        {
            return true;
        }
    }
    return false;
}

AParam AActiveUnit::IsFacingTarget(const AParams& params)
{
    Toshi::TVector3 direction = m_oTargetPosition - m_pSteer->GetPosition();
    direction.Normalise();
    float cosine = Toshi::TVector3::DotProduct(m_pSteer->GetFacingDir(), direction);
    return AParam(cosine >= 0.7f ? true : false);
}

AParam AActiveUnit::IsFacingOppositeTargetsFacing(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid() || !m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    return AParam(Toshi::TVector3::DotProduct(m_pSteer->GetFacingDir(), m_oTargetedUnit->GetUnit()->GetSteer().GetFacingDir()) <= -0.7f);
}

AParam AActiveUnit::IsTargetFlockBetter(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!GetFlock())
    {
        return AParam(true);
    }
    if (IsFlockAlpha() == true)
    {
        return AParam(false);
    }
    AFlock* flock = static_cast<AActiveUnit*>(target)->GetFlock();
    if (flock && flock->GetFlockSize() > GetFlock()->GetFlockSize() && !flock->IsFlockFull())
    {
        return AParam(true);
    }
    return AParam(false);
}

// Parameters: up to three flags of the steering command.
AParam AActiveUnit::SeekTarget(const AParams& params)
{
    AParam result;
    if (m_oTargetedUnit != 0 && m_oTargetedUnit->GetUnit() != 0 && m_pSteer != 0)
    {
        if (params.NumParams() == 3)
        {
            result = m_pSteer->Command_SetTargetUnit(*m_oTargetedUnit->GetUnit(), params.GetParam(0).GetBool(), params.GetParam(1).GetBool(), params.GetParam(2).GetBool());
        }
        if (params.NumParams() == 2)
        {
            result = m_pSteer->Command_SetTargetUnit(*m_oTargetedUnit->GetUnit(), params.GetParam(0).GetBool(), params.GetParam(1).GetBool(), false);
        }
        else if (params.NumParams() == 1)
        {
            result = m_pSteer->Command_SetTargetUnit(*m_oTargetedUnit->GetUnit(), params.GetParam(0).GetBool(), false, false);
        }
        else
        {
            result = m_pSteer->Command_SetTargetUnit(*m_oTargetedUnit->GetUnit(), false, false, false);
        }
        APerception* perception = m_oTargetedUnit->GetUnit()->GetPerception();
        if (perception && result.GetBool() == true)
        {
            perception->AddUnitToPerception(*m_oTargetedUnit->GetUnit(), *this, true);
        }
        return result;
    }
    return AParam(false);
}

bool AActiveUnit::Serialise(ASaveData& data)
{
    if (m_pDriveManager)
    {
        m_pDriveManager->Serialise(data);
    }
    if (m_ucDrive == ADrivesEnumeration::DRIVE_COMMUNICATE || m_ucDrive == ADrivesEnumeration::DRIVE_DIRECTIVE || m_ucDrive == ADrivesEnumeration::DRIVE_COMMAND)
    {
        m_ucDrive = ADrivesEnumeration::DRIVE_IDLE;
    }
    data.PutValue("PrimaryDrive", m_ucDrive);
    data.StartSubSection("Vars");
    for (int i = 0; i < 13; i++)
    {
        data.PutValue(m_szVarNames[i], m_afVar[i]);
    }
    data.EndSubSection("Vars");
    data.StartSubSection("DriveRates");
    for (int j = 0; j < 7; j++)
    {
        data.PutValue(g_83db88[j], m_afDriveRate[j]);
    }
    data.EndSubSection("DriveRates");
    unsigned short flags = static_cast<unsigned short>(m_uiActiveFlags & 0x3024);
    data.PutValue("RTFlags", flags);
    {
        Toshi::TCString anim;
        bool dead = false;
        if (IsUnitDead() == true)
        {
            dead = m_pAnimatableObject->GetLastLockedPose(anim);
        }
        data.PutValue("IsDead", dead);
        if (dead == true)
        {
            data.PutValue("Anim", anim);
        }
    }
    data.PutValue("HackCountDownTime", m_unk20C);
    int lod = m_eSimLOD;
    data.PutValue("SimLOD", lod);
    SerialiseSteeringObject(data);
    if (m_pPerception)
    {
        m_pPerception->Serialise(data);
    }
    if (m_pTerritory)
    {
        m_pTerritory->Serialise(data);
    }
    return true;
}

bool AActiveUnit::Deserialise(ASaveData& data)
{
    if (m_pDriveManager)
    {
        m_pDriveManager->Deserialise(data);
    }
    data.GetValue("PrimaryDrive", m_ucDrive);
    data.StartSubSection("Vars");
    // The last of the variables came with version 1
    if (data.GetClassVersionMinor(m_sClass) > 0)
    {
        for (int i = 0; i < 13; i++)
        {
            data.GetValue(m_szVarNames[i], m_afVar[i]);
        }
    }
    else
    {
        for (int i = 0; i < 12; i++)
        {
            data.GetValue(m_szVarNames[i], m_afVar[i]);
        }
        m_afVar[12] = 1.0f;
    }
    data.EndSubSection("Vars");
    data.StartSubSection("DriveRates");
    for (int j = 0; j < 7; j++)
    {
        data.GetValue(g_83db88[j], m_afDriveRate[j]);
    }
    data.EndSubSection("DriveRates");
    if (data.GetClassVersionMinor(m_sClass) < 1)
    {
        unsigned short flags;
        data.GetValue("RTFlags16", flags);
        m_uiActiveFlags = flags;
    }
    else
    {
        data.GetValue("RTFlags", m_uiActiveFlags);
    }
    {
        Toshi::TCString anim;
        Toshi::TCString name;
        bool dead;
        data.GetValue("IsDead", dead);
        // A dead unit lies in the last pose of its death animation again
        if (dead == true)
        {
            data.GetValue("Anim", anim);
            m_ucDrive = ADrivesEnumeration::DRIVE_DEAD;
            OBJECT_ANIM_STATES state;
            unsigned int id;
            if (m_pAnimatableObject->FindAnimation(anim, state, id) == true && m_pAnimatableObject->GetAnimName(state, id, name) == true)
            {
                m_pAnimatableObject->SetAutoMovementBlending(false);
                AAnimationRef* animation = const_cast<AAnimationRef*>(m_pAnimatableObject->PlayAnimExplicitInstant(
                    state, id, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP,
                    AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
                    AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false));
                if (animation)
                {
                    m_pAnimatableObject->SetAutoLinkOff(state, name, true);
                    m_pAnimatableObject->SetAnimParamsDirect(animation, 1.0f, 1.0f, m_pAnimatableObject->GetAnimLength(animation));
                    m_pAnimatableObject->SetLockLastPose(state, name, true);
                    m_uiActiveFlags |= 1;
                }
            }
        }
    }
    data.GetValue("HackCountDownTime", m_unk20C);
    int lod;
    data.GetValue("SimLOD", lod);
    m_eSimLOD = static_cast<AUnitLOD>(lod);
    if (data.GetClassVersionMinor(m_sClass) < 2)
    {
        Toshi::TVector3 position;
        Toshi::TVector3 direction;
        data.GetValue("Pos", position);
        data.GetValue("Dir", direction);
        InitialiseUnit(position, direction);
    }
    else
    {
        DeserialiseSteeringObject(data);
        SetCreatureSteerTraits();
    }
    if (m_pPerception)
    {
        m_pPerception->Deserialise(data);
    }
    if (m_pTerritory)
    {
        m_pTerritory->Deserialise(data);
    }
    return true;
}

