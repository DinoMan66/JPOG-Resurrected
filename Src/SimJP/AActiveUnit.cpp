// AActiveUnit: state flags, script functions and simple accessors.
#include "AFlock.h"
#include "TCString.h"
#include "AParams.h"
#include "AUnitBehaviour.h"
#include "ALocatorSet.h"
#include "AActiveUnit.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"

extern AWallManager* g_8500a8;
#include "AUnitDinosaur.h"
#include "ASteer.h"
#include "AAnimatableObject.h"
#include "ACreatureSteer.h"
#include "AUnitHelicopter.h"
#include "ABuildingSteer.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AActiveUnit)

AAccessorTable* __stdcall AActiveUnit::StaticGetAccessorTable()
{
    return &ms_oAccessorTable;
}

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

bool AActiveUnit::IsNearLure()
{
    return (m_uiActiveFlags & 0x100000) != 0;
}

void AActiveUnit::SetNoLongerNearLure()
{
    m_uiActiveFlags &= ~0x100000;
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
    return m_oTargetedUnit.Get() != 0 ? m_oTargetedUnit.Get()->m_pUnit : 0;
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
    if (m_pFlock != 0)
    {
        if (m_pFlock->GetAlphaUnit() == this)
        {
            return true;
        }
        return false;
    }
    return false;
}

bool AActiveUnit::EatUnit(float amount)
{
    if ((m_uiActiveFlags & 0x40000) == 0)
    {
        return false;
    }
    return f4a8b60(amount);
}

void AActiveUnit::ForceDriveRefresh()
{
    if (m_pDriveManager)
    {
        m_pDriveManager->ForceRefresh();
    }
}

const Toshi::TManagedPtr<AUnitProxy>& AActiveUnit::GetNearbyLure()
{
    return m_oNearbyLure;
}

const bool AActiveUnit::IsCommandListEmpty() const
{
    return m_oDirectives.IsEmpty();
}

const float AActiveUnit::GetDriveRate(unsigned int drive) const
{
    return m_afDriveRate[drive];
}

void AActiveUnit::AddCommandInstruction(ADirectivesList::eDirectiveTypesEnum type)
{
    m_oDirectives.Add(type);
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

AUnitTerritory* AActiveUnit::GetTerritory() const
{
    return m_pTerritory;
}

AUnitBehaviour* AActiveUnit::GetBehaviour()
{
    return m_pBehaviour;
}

APerception* AActiveUnit::GetPerception() const
{
    return m_pPerception;
}

const Toshi::TVector3& AActiveUnit::GetTargetPosition()
{
    return m_oTargetPosition;
}

void AActiveUnit::SetTargetPosition(const Toshi::TVector3& position)
{
    m_oTargetPosition = position;
}

const char* AActiveUnit::GetVarName(unsigned int var) const
{
    return ms_apszVarNames[var];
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
    f4df930(deltaTime);
}

bool AActiveUnit::Imp_UpdateMovement(float)
{
    return f4df8f0(m_unkB4);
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

AParam AActiveUnit::DeleteCurrentCommand(const AParams& params)
{
    return DeleteCurrent(m_oDirectives, params);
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

AParam AActiveUnit::HasMusterTarget(const AParams&)
{
    return AParam(HasMusterTarget());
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
    bool locked = false;
    if ((m_uiActiveFlags & 0x1) != 0)
    {
        locked = true;
    }
    return AParam(locked);
}

AParam AActiveUnit::WantDeadCollision(const AParams&)
{
    bool want = false;
    if ((m_uiUnitFlags & 0x10000000) != 0)
    {
        want = true;
    }
    return AParam(want);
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
    f4dfb50();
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
    return AParam(f4a8b10(params.GetParam(0).GetBool()));
}

AParam AActiveUnit::SetDefenseRoar(const AParams& params)
{
    return AParam(f4a8940(params.GetParam(0).GetBool()));
}

AParam AActiveUnit::IsTargetLatchedOn(const AParams&)
{
    return AParam(m_pAnimatableObject->GetLocatorSet()->AreAnyLocatorsLocked());
}

AParam AActiveUnit::IsAutoMovementBlendOn(const AParams&)
{
    return AParam(m_pAnimatableObject->f654d00());
}

AParam AActiveUnit::LeaveFlock(const AParams&)
{
    f4a7dc0();
    return AParam(true);
}

AParam AActiveUnit::LookEnd(const AParams&)
{
    if (m_pAnimatableObject != 0)
    {
        m_pAnimatableObject->f654a60();
    }
    return AParam(true);
}

AParam AActiveUnit::StopLook(const AParams&)
{
    m_pAnimatableObject->f654a60();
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
    return AParam(AcquireTarget(params.GetParam(0).GetString(), f4be1b0, m_oTargetedUnit));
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
    if (!f4a7e20(1.0f))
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
        return AParam(m_pAnimatableObject->f654af0());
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
    return AParam(f4a9340(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::SetSpeedModifierWalk(const AParams& params)
{
    return AParam(f4a9410(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::IsAwayFromFlock(const AParams& params)
{
    return AParam(f4a7e20(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::IsUnitInsideTerritory(const AParams& params)
{
    return AParam(f4a80b0(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::SeekRandomPointInsideTerritory(const AParams& params)
{
    return AParam(f4a7f90(params.GetParam(0).GetFloat()));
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

AParam AActiveUnit::JoinTargetFlock(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target != 0)
    {
        return AParam(f4a7c00(target));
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
    return static_cast<AActiveUnit*>(target)->f4b0300(params);
}

AParam AActiveUnit::PlayAnimLoopingTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->f4afe10(params);
}

AParam AActiveUnit::SendParkEventTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->f4b9200(params);
}

AParam AActiveUnit::StopAnimStateTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->f4b0750(params);
}

AParam AActiveUnit::StopAnimTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->f4b07b0(params);
}

AParam AActiveUnit::StopLookTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->f4b1e10(params);
}

AParam AActiveUnit::UpdateDeltaVariableTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->f4b28c0(params);
}

AParam AActiveUnit::AcquireClosestAliveUnit(const AParams&)
{
    if ((m_uiActiveFlags & 0x40) != 0)
    {
        return AParam(AcquireTarget(f4be260, m_oTargetedUnit));
    }
    return AParam(AcquireTarget(AnyAliveUnitCompare, m_oTargetedUnit));
}

AParam AActiveUnit::IsTargetTerritoryScriptRunning(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return AParam((static_cast<AActiveUnit*>(target)->m_uiActiveFlags & 0x10) ? true : false);
}

AParam AActiveUnit::LockTargetTerritoryBhvr(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(true);
    }
    if (params.GetParam(0).GetBool() != true)
    {
        static_cast<AActiveUnit*>(target)->m_uiActiveFlags &= ~0x8;
    }
    else
    {
        static_cast<AActiveUnit*>(target)->m_uiActiveFlags |= 0x8;
    }
    return AParam(true);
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
    if (GetVar(0x2c) > 0.0f)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IAmLarge(const AParams&)
{
    if (GetVar(6) >= 12.0f)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IAmSmall(const AParams&)
{
    if (GetVar(6) <= 5.0f)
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
        return AParam(m_pAnimatableObject->f651cc0(value));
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
    bool value = false;
    if (params.NumParams() == 2)
    {
        value = params.GetParam(1).GetBool();
    }
    if (m_pAnimatableObject != 0)
    {
        return AParam(m_pAnimatableObject->f652120(f4a6600(params.GetParam(0).GetString()), value));
    }
    return AParam(false);
}

AParam AActiveUnit::AnimStateFinished(const AParams& params)
{
    if (m_pAnimatableObject == 0)
    {
        return AParam(true);
    }
    return AParam(m_pAnimatableObject->GetNotificationAuto(f4a6600(params.GetParam(0).GetString())));
}

AParam AActiveUnit::StopAnimState(const AParams& params)
{
    if (m_pAnimatableObject == 0)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->f651c60(f4a6600(params.GetParam(0).GetString())));
}

AParam AActiveUnit::SetSeekAnim(const AParams& params)
{
    if (m_pAnimatableObject == 0)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->f654a90(f4a6600(params.GetParam(0).GetString())));
}

AParam AActiveUnit::SetLookSpeed(const AParams& params)
{
    return AParam(m_pAnimatableObject->f654a40(params.GetParam(0).GetFloat()));
}

AParam AActiveUnit::IsRandomLookTimerUp(const AParams&)
{
    return AParam(m_oLookTimer.f4a5d40());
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
    return AParam(f4dfbe0(params.GetParam(0).GetInt32()));
}

AParam AActiveUnit::ClearMusterTarget(const AParams&)
{
    m_oMusterTarget = 0;
    return AParam(true);
}

AParam AActiveUnit::IsTargetTerritoryAllowed(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsDinosaur() != true)
    {
        return AParam(false);
    }
    return AParam(static_cast<AActiveUnit*>(target)->f4a9140());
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
    if (m_oTargetedUnit.Get())
    {
        AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
        if (target)
        {
            return AParam(target->GetSteerPointer()->Command_StandStill());
        }
    }
    return AParam(false);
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
    if (!m_oTargetedUnit.Get())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target)
    {
        return AParam(target->IsUnitWaitingToDie());
    }
    return AParam(false);
}

AParam AActiveUnit::IsHumanAttached(const AParams&)
{
    if (!m_oTargetedUnit.Get())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target)
    {
        return AParam(target->IsUnitAttached());
    }
    return AParam(false);
}

AParam AActiveUnit::IsTargetSameSpecies(const AParams&)
{
    if (!m_oTargetedUnit.Get())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target)
    {
        return AParam(m_pTypeInfo == target->GetTypeInfo());
    }
    return AParam(false);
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
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->IsAnimLoaded(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString()));
}

AParam AActiveUnit::StopAnim(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->StopAnimExplicit(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString()));
}

AParam AActiveUnit::StopAnimInstant(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->StopAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString()));
}

AParam AActiveUnit::SetAutoLinkAnimOff(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->SetAutoLinkOff(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
}

AParam AActiveUnit::SetLockLastPose(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
}

AParam AActiveUnit::IsRandomAnimLoaded(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    unsigned int id;
    return AParam(m_pAnimatableObject->GetRandomAnimationID(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), id));
}

AParam AActiveUnit::PlayAnimParamTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsActiveUnit() == true)
    {
        return static_cast<AActiveUnit*>(target)->PlayAnimParam(params);
    }
    return AParam(false);
}

AParam AActiveUnit::SetInterpolation(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_iSteerEffect = 0;
        m_pSteer->StopSteeringEffect();
    }
    else
    {
        m_iSteerEffect = 6;
        m_pSteer->StartSteeringEffect();
    }
    return AParam(true);
}

AParam AActiveUnit::InitStressHealthDecr(const AParams&)
{
    if (IsDinosaur() == true)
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
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), looping));
}

AParam AActiveUnit::StopAnimLinked(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    return AParam(m_pAnimatableObject->StopAnimLinked(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetString(), params.GetParam(3).GetBool()));
}

AParam AActiveUnit::SetWalkBackMode(const AParams& params)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    if (params.GetParam(0).GetBool() == true)
    {
        m_pAnimatableObject->SetMoveMode(false);
    }
    m_pAnimatableObject->SetFacingLock(params.GetParam(0).GetBool());
    return AParam(m_pAnimatableObject->SetMoveWalkBack(params.GetParam(0).GetBool()));
}

AParam AActiveUnit::SetAutoLinkAnimOffTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsA(AVisibleUnit::m_sClass) == true)
    {
        AAnimatableObject* animatable = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
        if (animatable)
        {
            return AParam(animatable->SetAutoLinkOff(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
        }
    }
    return AParam(false);
}

AParam AActiveUnit::SetInterpolationTarget(const AParams& params)
{
    if (!m_oTargetedUnit.Get())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target)
    {
        if (target->IsActiveUnit() != true)
        {
            return AParam(false);
        }
        return static_cast<AActiveUnit*>(target)->SetInterpolation(params);
    }
    return AParam(false);
}

AParam AActiveUnit::SetTargetHurt(const AParams& params)
{
    if (!m_oTargetedUnit.Get())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target)
    {
        if (target->IsActiveUnit() != true)
        {
            return AParam(false);
        }
        return static_cast<AActiveUnit*>(target)->SetHurt(params);
    }
    return AParam(false);
}

AParam AActiveUnit::SetVehicleInterpolation(const AParams& params)
{
    if (params.GetParam(0).GetBool() != true)
    {
        m_iSteerEffect = 0;
        m_pSteer->StopSteeringEffect();
    }
    else
    {
        m_iSteerEffect = 7;
        m_afVar[17] = params.GetParam(1).GetFloat();
        m_pSteer->StartSteeringEffect();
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

AParam AActiveUnit::SetDispInjured(const AParams& params)
{
    if (params.GetParam(0).GetBool())
    {
        AUnit* target = GetTargetedUnit();
        if (target && target->IsActiveUnit() == true)
        {
            if (!params.GetParam(1).GetBool())
            {
                static_cast<AActiveUnit*>(target)->m_uiActiveFlags &= ~0x80000;
            }
            else
            {
                static_cast<AActiveUnit*>(target)->m_uiActiveFlags |= 0x80000;
            }
        }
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

AUnitOrders* __stdcall AActiveUnit::StaticGetOrders()
{
    return AUnit::StaticGetOrders();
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
