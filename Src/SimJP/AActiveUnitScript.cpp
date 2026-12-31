// AActiveUnit: the functions that the behaviour files call on a unit and on its target.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AAnimationRef.h"
#include "AApplication.h"
#include "ABehavoirSimLOD.h"
#include "ACreatureSteer.h"
#include "ADinoEventTypes.h"
#include "AFlock.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AParams.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASafariSteer.h"
#include "ASecurityManager.h"
#include "ASimJPTerrain.h"
#include "ASteer.h"
#include "AUnitBehaviour.h"
#include "AUnitBuilding.h"
#include "AUnitDinosaur.h"
#include "AUnitIcons.h"
#include "AUnitManager.h"
#include "AUnitTerritory.h"
#include "AVisShelterComponent.h"
#include "AVisitorInterface.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "PPropertyValue.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitBehaviourMgr.h"
#include "TMath.h"
#include "AUnitSelection.h"
#include "ATreeManager.h"

static const float s_fPushForce = 15.0f;
static const float s_afInitialVars[13] =
{
    0.79f, 0.79f, 0.0f, 0.0f, 0.0f, 0.7f, 0.2f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f
};
static const float s_fWasteRange = 0.5f;
static const float s_fVarRange = 0.2f;

static const Toshi::TCString s_sBodyLocator("D");
static const Toshi::TCString s_sMeatPiece("meatpce");
static const Toshi::TCString s_sMouthLocator("Mouth");

void AActiveUnit::OnDestroy()
{
    m_pUnitManager->GetUnitIcons()->RemoveIcon(m_uiUID);
    LeaveFlock();
    AVisibleUnit::OnDestroy();
}

// The unit's variables (food, water, sleep, ...) start at random
bool AActiveUnit::LoadUnitVariables()
{
    AUnit::LoadUnitVariables();
    Toshi::TCString name;
    for (int i = 0; i < 13; i++)
    {
        m_afVar[i] = g_oApplication.GetRootTask()->GetRandom().GetFloat() * s_fVarRange + s_afInitialVars[i];
    }
    m_afVar[2] = g_oApplication.GetRootTask()->GetRandom().GetFloat() * s_fWasteRange;
    m_afVar[11] = m_pfTraits[0];
    m_afVar[10] = s_afInitialVars[10];
    m_afVar[4] = s_afInitialVars[4];
    return true;
}

void AActiveUnit::ResetBehaviours()
{
    if (m_pBehaviour)
    {
        m_pBehaviour->ResetBehaviours();
        m_unkA5 = 0;
        m_unkA6 = 0;
    }
    if (m_pAnimatableObject)
    {
        m_pAnimatableObject->StopAllUserAnimations(false);
        m_pAnimatableObject->SetAutoMovementBlending(true);
    }
    DrivesSwitched();
}

// A vehicle flattens the unit
bool AActiveUnit::SquashUnit()
{
    Toshi::TVector3 scale(1.0f, 1.0f, 0.1f);
    m_pAnimatableObject->SetScaleDirect(scale);
    m_afVar[11] = 0.0f;
    if (m_pDriveManager)
    {
        m_pDriveManager->ForceRefresh();
    }
    SetKillCause(2);
    if (IsDinosaur())
    {
        AVisitorInterface::DinoSlaughtered(static_cast<AUnitDinosaur*>(this));
    }
    return true;
}

bool AActiveUnit::CreateKnockMusterZone(bool angry, AUnit* target)
{
    Toshi::TManagedPtr<AUnitProxy> mustered;
    AcquireTarget(KnockMusterCompare, mustered);
    if (IsDinosaur() == true && static_cast<AUnitDinosaur*>(this)->IsCarnivore() == true)
    {
        if (!target)
        {
            target = GetTargetedUnit();
        }
        if (target)
        {
            if (target->IsDinosaur() && CanMusterAngryAttack() && (m_uiActiveFlags & 0x20) && !angry)
            {
                m_uiActiveFlags |= 0x800000;
            }
            static_cast<AUnitDinosaur*>(this)->MusterUnit(Toshi::TVector3::VEC_POSX, *target, static_cast<AUnitDinosaur::EMUSTERPRIORITY>(1));
        }
    }
    return true;
}

void AActiveUnit::SetUnitStuck(bool stuck)
{
    if (!stuck)
    {
        SetStuckFlag(false);
        if (m_pSteer->IsA(ACreatureSteer::m_sClass) == true)
        {
            ACreatureSteer* steer = static_cast<ACreatureSteer*>(m_pSteer);
            if (steer->GetSteerStuck() == true)
            {
                steer->ClearSteerStuck();
                if (IsDinosaur() == true && static_cast<AUnitDinosaur*>(this)->IsComatose() == true)
                {
                    static_cast<AUnitDinosaur*>(this)->ClearComatose();
                }
            }
        }
    }
    else
    {
        SetStuckFlag(true);
        if (IsDinosaur() == true)
        {
            if (m_uiActiveFlags & 0x20)
            {
                if (m_uiActiveFlags & 0x1000000)
                {
                    static_cast<AUnitDinosaur*>(this)->DecreaseRampageTime(10000.0f);
                }
            }
            else if (!static_cast<AUnitDinosaur*>(this)->IsComatose())
            {
                m_afVar[7] = 1.0f;
            }
        }
    }
}

void AActiveUnit::UnitHasExitedBuilding(AUnit& building, AUnit::LeaveBuildingReason reason)
{
    if (m_pTerritory && m_pTerritory->GetNumFactors() == 0)
    {
        Toshi::TVector3 position = m_pSteer->GetPosition();
        m_pTerritory->AddTerritoryFactor(static_cast<AUnitTerritory::TERRITORY_FACTORS>(3), position, GetTrait(0x21), *this);
    }
    ResetBehaviours();
    SetMachineLocked(false);
    AParams params;
    params.SetNumParams(1);
    params.SetParam(0, AParam(1.0f));
    SetSpeedModifierWalk(params);
    AUnit::UnitHasExitedBuilding(building, reason);
    SetCreatureSteerTraits();
}

bool AActiveUnit::SendParkEventInternal(int event)
{
    AParkEventSystem* events = AParkManager::GetParkEventSystem();
    if (event != -1 && IsDinosaur())
    {
        // Every event has a version for carnivores
        int id = ADinoEventTypes::GetEventID(static_cast<ADinoEventTypes::EDINO_EVENT_TYPES>(event), static_cast<AUnitDinosaur*>(this)->IsCarnivore() ? 1 : 0);
        events->AddUnitEvent(id, m_oProxy, PPropertyValue(Imp_GetScreenName()));
        return true;
    }
    return false;
}

bool AActiveUnit::SendParkEventInternal(const Toshi::TWString& event)
{
    AParkEventSystem* events = AParkManager::GetParkEventSystem();
    if (IsDinosaur())
    {
        int isCarnivore = static_cast<AUnitDinosaur*>(this)->IsCarnivore() ? 1 : 0;
        int id = ADinoEventTypes::GetEventID(Toshi::TWString(event.GetString(0)), isCarnivore);
        if (id != -1)
        {
            events->AddUnitEvent(id, m_oProxy, PPropertyValue(Imp_GetScreenName()));
            return true;
        }
    }
    return false;
}

AParam AActiveUnit::SendComataseEvent(const AParams&)
{
    SendParkEventInternal(5);
    return AParam(true);
}

AParam AActiveUnit::SendParkEvent(const AParams& params)
{
    return AParam(SendParkEventInternal(Toshi::TWString(params.GetParam(0).GetString())));
}

AParam AActiveUnit::IsSteerStuck(const AParams&)
{
    if (IsDinosaur() == true)
    {
        return AParam(static_cast<AUnitDinosaur*>(this)->GetStuckFlag());
    }
    return AParam(false);
}

AParam AActiveUnit::IsKnockRecoil(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target)
    {
        return AParam(IsKnockRecoil(target));
    }
    return AParam(false);
}

AParam AActiveUnit::LockDeadPose(const AParams&)
{
    if (!(m_uiActiveFlags & 0x1))
    {
        m_uiActiveFlags |= 0x1;
        if (IsDinosaur() == true && WantKilledEvent() == true)
        {
            SendParkEventInternal(2);
        }
        LeaveFlock();
    }
    return AParam(true);
}

AParam AActiveUnit::GetNumPassedParamTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsActiveUnit() == true && static_cast<AActiveUnit*>(target)->m_pBehaviour)
    {
        return AParam(static_cast<AActiveUnit*>(target)->m_pBehaviour->GetPassedParams().NumParams());
    }
    return AParam(0);
}

AParam AActiveUnit::SetRageIcon(const AParams& params)
{
    bool show = params.GetParam(0).GetBool();
    m_pUnitManager->GetUnitIcons()->UpdateIcon(this, show);
    if (show != true)
    {
        m_uiActiveFlags |= 0x2000000;
    }
    else
    {
        m_uiActiveFlags &= ~0x22000000;
    }
    return AParam(true);
}

AParam AActiveUnit::FaceSetPosition(const AParams&)
{
    Toshi::TVector3 direction = m_oTargetPosition;
    Toshi::TVector3 position = m_pSteer->GetPosition();
    direction.Subtract(position);
    direction.y = 0.0f;
    direction.Normalise();
    return AParam(m_pSteer->Command_FaceDirection(direction));
}

AParam AActiveUnit::FaceWaterPoint(const AParams&)
{
    if (m_pSteer)
    {
        Toshi::TVector3 position = m_pSteer->GetPosition();
        Toshi::TVector3 direction = m_oTargetPosition - position;
        direction.Normalise();
        m_pSteer->Command_FaceDirection(direction);
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IsKillCause(const AParams& params)
{
    if (IsDinosaur() == true)
    {
        AUnitDinosaur* dino = static_cast<AUnitDinosaur*>(this);
        if (params.GetParam(0).GetString().CompareNoCase(dino->GetKillCauseString(dino->m_uiKillCause), -1) == 0)
        {
            return AParam(true);
        }
    }
    return AParam(false);
}

AParam AActiveUnit::IsTargetInBuilding(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    bool isInside = m_oTargetedUnit->GetUnit()->GetCurrentlyInsideBuilding() != 0;
    return AParam(isInside == true ? true : false);
}

AParam AActiveUnit::SetLockFacing(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        if (!params.GetParam(0).GetBool())
        {
            m_pSteer->SetFacingDir(const_cast<Toshi::TVector3&>(m_pAnimatableObject->GetFacing()));
        }
        m_pAnimatableObject->SetFacingLock(params.GetParam(0).GetBool());
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::SetStuckFlag(const AParams& params)
{
    SetStuckFlag(params.GetParam(0).GetBool());
    if (params.GetParam(0).GetBool() == true && IsDinosaur() == true && (m_uiActiveFlags & 0x20) && (m_uiActiveFlags & 0x1000000))
    {
        static_cast<AUnitDinosaur*>(this)->DecreaseRampageTime(10000.0f);
    }
    return AParam(true);
}

AParam AActiveUnit::AcquireHuman(const AParams&)
{
    if (AcquireTarget(IsHumanUnitCompare, m_oTargetedUnit) && !m_oTargetedUnit->GetUnit()->IsUnitInBuilding()
        && !IsLineToUnitObstructed(*m_oTargetedUnit->GetUnit()))
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::AcquireFlockTarget(const AParams& params)
{
    bool found;
    if (params.GetParam(0).GetBool() == true)
    {
        found = AcquireTarget(IsFlockPlaymateCompare, m_oTargetedUnit);
    }
    else
    {
        found = AcquireTarget(IsPlaymateCompare, m_oTargetedUnit);
    }
    if (found && !m_oTargetedUnit->GetUnit()->IsUnitInBuilding() && !IsLineToUnitObstructed(*m_oTargetedUnit->GetUnit()))
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::AlertFenceJumpBreakout(const AParams&)
{
    Toshi::TVector3 position = m_pSteer->GetPosition();
    Toshi::TVector2 position2D;
    position2D.SetXZFromVector3(position);
    Toshi::TManagedPtr<AUnitProxy> proxy = m_oProxy;
    AParkManager::GetSecurityManager()->AlertBreakout(position2D, proxy);
    return AParam(true);
}

AParam AActiveUnit::IsFenceElectrified(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    AWallUnitNode* wall = AParkManager::GetWallManager()->GetWall(m_oTargetedUnit->GetUnit());
    return AParam(wall != 0 ? (wall->m_uiFlags & 0x100) != 0 : false);
}

AParam AActiveUnit::SetCommandDrive(const AParams&)
{
    AParams params;
    SetCommandMode();
    if (m_pDriveManager)
    {
        m_pDriveManager->ForceRefresh();
    }
    DeleteAll(m_oDirectives, params);
    m_oDirectives.NewDirective(0xC);
    m_pBehaviour->ForceBehaviour(ADrivesEnumeration::DRIVE_COMMAND);
    return AParam(true);
}

AParam AActiveUnit::SetDeathDrive(const AParams&)
{
    AParams params;
    if (m_pDriveManager)
    {
        m_pDriveManager->m_ucPrimaryDrive = ADrivesEnumeration::DRIVE_DEAD;
    }
    m_ucDrive = ADrivesEnumeration::DRIVE_DEAD;
    if (m_pDriveManager)
    {
        m_pDriveManager->ForceRefresh();
    }
    DeleteAll(m_oDirectives, params);
    m_pBehaviour->ResetBehaviours();
    m_pBehaviour->ForceBehaviour(ADrivesEnumeration::DRIVE_COMMAND);
    m_unkA6 = 0;
    return AParam(true);
}

AParam AActiveUnit::SetDefenseRoarTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsDinosaur())
    {
        static_cast<AActiveUnit*>(target)->m_unkD8 = m_oProxy;
        return static_cast<AActiveUnit*>(target)->SetDefenseRoar(params);
    }
    return AParam(false);
}

AParam AActiveUnit::GetDefenseTarget(const AParams&)
{
    if (!m_unkD8.IsValid())
    {
        return AParam(false);
    }
    if (!m_unkD8->GetUnit())
    {
        return AParam(false);
    }
    m_oTargetedUnit = m_unkD8;
    return AParam(true);
}

AParam AActiveUnit::GetMusterTarget(const AParams&)
{
    if (HasMusterTarget() == true)
    {
        m_oTargetedUnit = m_oMusterTarget;
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::GetFlockTarget(const AParams&)
{
    AFlock* flock = GetFlock();
    if (flock)
    {
        AUnit* target = flock->GetFlockTarget();
        if (target)
        {
            m_oTargetedUnit = target->m_oProxy;
            return AParam(true);
        }
    }
    return AParam(false);
}

AParam AActiveUnit::FaceTarget(const AParams&)
{
    if (m_pSteer && m_oTargetedUnit.IsValid() && m_oTargetedUnit->GetUnit())
    {
        Toshi::TVector3 direction = m_oTargetedUnit->GetUnit()->m_pSteer->GetPosition();
        Toshi::TVector3 position = m_pSteer->GetPosition();
        direction.Subtract(position);
        direction.y = 0.0f;
        direction.Normalise();
        m_pSteer->Command_FaceDirection(direction);
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::FaceTargetInstant(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    Toshi::TVector3 targetPosition = m_oTargetedUnit->GetUnit()->m_pSteer->GetPosition();
    Toshi::TVector3 position = m_pSteer->GetPosition();
    Toshi::TVector3 direction;
    direction = targetPosition - position;
    direction.y = 0.0f;
    direction.Normalise();
    m_pSteer->SetFacingDir(direction);
    return AParam(true);
}

AParam AActiveUnit::SetTargetToFaceMe(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit->GetUnit();
    if (!target)
    {
        return AParam(false);
    }
    Toshi::TVector3 position = m_pSteer->GetPosition();
    Toshi::TVector3 targetPosition = target->m_pSteer->GetPosition();
    Toshi::TVector3 direction;
    direction = position - targetPosition;
    direction.y = 0.0f;
    direction.Normalise();
    target->m_pSteer->SetFacingDir(direction);
    return AParam(true);
}

AParam AActiveUnit::FaceTargetsFacing(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    Toshi::TVector3 facing;
    facing = m_oTargetedUnit->GetUnit()->m_pSteer->GetFacingDir();
    return AParam(m_pSteer->Command_FaceDirection(facing));
}

AParam AActiveUnit::IsTargetOnLeft(const AParams&)
{
    if (!m_oTargetedUnit.IsValid() || !m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    Toshi::TVector3 targetPosition = m_oTargetedUnit->GetUnit()->m_pSteer->GetPosition();
    Toshi::TVector3 position = m_pSteer->GetPosition();
    Toshi::TVector3 direction;
    direction = targetPosition - position;
    direction.Normalise();
    Toshi::TVector3 facing = m_pSteer->GetFacingDir();
    Toshi::TVector3 cross;
    cross.CrossProduct(facing, direction);
    if (cross.y > 0.0f)
    {
        return AParam(false);
    }
    return AParam(true);
}

AParam AActiveUnit::IsAnimPlayingTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsA(AVisibleUnit::m_sClass) == true)
    {
        AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
        if (object)
        {
            bool looping = false;
            if (params.NumParams() == 3)
            {
                looping = params.GetParam(2).GetBool();
            }
            return AParam(object->IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), looping));
        }
    }
    return AParam(false);
}

AParam AActiveUnit::IsTargetHuman(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    if (m_oTargetedUnit->GetUnit()->IsHuman() == true)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::IsTargetVehicle(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    if (m_oTargetedUnit->GetUnit()->IsVehicle() == true)
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::SetRunMode(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        if (m_pAnimatableObject->IsMoveInjured() == true || (m_uiUnitFlags & 0x4000000))
        {
            return AParam(m_pAnimatableObject->SetMoveMode(false));
        }
        return AParam(m_pAnimatableObject->SetMoveMode(params.GetParam(0).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::SetTargetsTargetToMe(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsActiveUnit() == true)
    {
        static_cast<AActiveUnit*>(target)->m_oTargetedUnit = m_oProxy;
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::StopAllUserAnimationsTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
    if (object)
    {
        return AParam(object->StopAllUserAnimations(false));
    }
    return AParam(false);
}

AParam AActiveUnit::SetAutoMovementBlendTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
    if (object)
    {
        return AParam(object->SetAutoMovementBlending(params.GetParam(0).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::SetLockLastPoseTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
    if (object)
    {
        return AParam(object->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
    }
    return AParam(false);
}

AParam AActiveUnit::StopAnimLinkedTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (target->IsA(AVisibleUnit::m_sClass) == true)
    {
        AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
        if (object)
        {
            return AParam(object->StopAnimLinked(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetString(), params.GetParam(3).GetBool()));
        }
    }
    return AParam(false);
}

AParam AActiveUnit::AddTerritoryFactor(const AParams& params)
{
    if (GetTerritory())
    {
        if (!m_oTargetedUnit.IsValid())
        {
            return AParam(GetTerritory()->AddTerritoryFactor(params.GetParam(0).GetString(), &m_oTargetPosition, 0, *this));
        }
        return AParam(GetTerritory()->AddTerritoryFactor(params.GetParam(0).GetString(), &m_oTargetPosition, m_oTargetedUnit->GetUnit(), *this));
    }
    return AParam(false);
}

AParam AActiveUnit::CreateKnockMusterZoneTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsActiveUnit())
    {
        if (params.GetParam(0).GetBool() == true && IsUnitScaredOfMe(*target) != true)
        {
            return AParam(false);
        }
        return AParam(static_cast<AActiveUnit*>(target)->CreateKnockMusterZone(params.GetParam(1).GetBool(), this));
    }
    return AParam(false);
}

AParam AActiveUnit::DestroyActionUnit(const AParams&)
{
    if (m_oActionUnit.IsValid())
    {
        AUnit* unit = m_oActionUnit->GetUnit();
        if (unit && s_sMeatPiece.CompareNoCase(unit->GetTypeInfo()->GetTypeName().GetCString().GetString(0), -1) == 0)
        {
            static_cast<AVisibleUnit*>(unit)->m_pAnimatableObject->DetachFromUnit(0);
            m_oActionUnit = 0;
            DestroyUnit(unit);
        }
    }
    return AParam(true);
}

AParam AActiveUnit::LockTargetMachine(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    if (m_oTargetedUnit->GetUnit()->IsActiveUnit() == true)
    {
        return AParam(static_cast<AActiveUnit*>(m_oTargetedUnit->GetUnit())->LockMachine(params));
    }
    return AParam(false);
}

// Puts a dead unit on the ground: its body sinks to the height of the terrain below it
AParam AActiveUnit::SetDeadTranslate(const AParams&)
{
    if (!m_pAnimatableObject)
    {
        return AParam(false);
    }
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    ALocator* locator = m_pAnimatableObject->GetLocatorSet()->GetLocator(s_sBodyLocator);
    if (locator)
    {
        Toshi::TVector3 position;
        locator->ForceBoneUpdate();
        locator->GetTranslate(position);
        position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
        m_pSteer->SetPosition(position);
        m_pAnimatableObject->SetTranslateLock(true);
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::SetMusterAngry(const AParams& params)
{
    AActiveUnit* unit = this;
    if (params.GetParam(1).GetBool())
    {
        AUnit* target = GetTargetedUnit();
        if (!target)
        {
            return AParam(false);
        }
        if (target->IsActiveUnit())
        {
            unit = static_cast<AActiveUnit*>(target);
        }
        else
        {
            return AParam(false);
        }
    }
    if (params.GetParam(0).GetBool())
    {
        unit->m_uiActiveFlags |= 0x400000;
    }
    else
    {
        unit->m_uiActiveFlags &= ~0x400000;
    }
    return AParam(true);
}

AParam AActiveUnit::SetMusterAngryAttack(const AParams& params)
{
    AActiveUnit* unit = this;
    if (params.GetParam(1).GetBool())
    {
        AUnit* target = GetTargetedUnit();
        if (!target)
        {
            return AParam(false);
        }
        if (target->IsActiveUnit())
        {
            unit = static_cast<AActiveUnit*>(target);
        }
        else
        {
            return AParam(false);
        }
    }
    if (params.GetParam(0).GetBool())
    {
        unit->m_uiActiveFlags |= 0x800000;
    }
    else
    {
        unit->m_uiActiveFlags &= ~0x800000;
    }
    return AParam(true);
}

AParam AActiveUnit::SetTargetPoint(const AParams& params)
{
    if (m_pSteer)
    {
        switch (params.NumParams())
        {
        case 1:
            return AParam(m_pSteer->Command_SetTargetPoint(params.GetParam(0).GetVector3(), 0));
        case 2:
        {
            Toshi::TVector3 facing = params.GetParam(1).GetVector3();
            return AParam(m_pSteer->Command_SetTargetPoint(params.GetParam(0).GetVector3(), &facing));
        }
        }
    }
    return AParam(false);
}

AParam AActiveUnit::EnterBuilding(const AParams& params)
{
    AUnit* target = m_oTargetedUnit.IsValid() ? m_oTargetedUnit->GetUnit() : 0;
    if (!target || !target->IsA(AUnitBuilding::m_sClass))
    {
        return AParam(false);
    }
    AUnitBuilding* building = static_cast<AUnitBuilding*>(target);
    if (static_cast<const AVisibleUnit*>(building)->GetComponent(AVisShelterComponent::m_sClass))
    {
        return AParam(false);
    }
    if (params.GetParam(0).GetBool() == true)
    {
        building->UnitEnterBuildingNetwork(*this, static_cast<AInteriorNetworkNames::NetworkTypes>(5), 0);
    }
    return AParam(true);
}

// The arguments that a script leaves out get the animation's defaults
AParam AActiveUnit::PlayAnimState(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        OBJECT_ANIM_STATES state = static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()));
        const AAnimationRef* animation = m_pAnimatableObject->PlayAnimState(
            state, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP, params.GetParam(1).GetBool(),
            AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
            AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
        return AParam(animation ? true : false);
    }
    return AParam(false);
}

AParam AActiveUnit::PlayAnimLinked(const AParams& params)
{
    if (m_pAnimatableObject)
    {
        OBJECT_ANIM_STATES state = static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()));
        const AAnimationRef* animation = m_pAnimatableObject->PlayAnimLinked(
            state, params.GetParam(1).GetString(), params.GetParam(2).GetString(), AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED,
            AAnimationRef::DEFAULT_ANIM_LOOP, params.GetParam(3).GetBool(), AAnimationRef::DEFAULT_ANIM_PRIORITY,
            AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START,
            AAnimationRef::DEFAULT_ANIM_END);
        return AParam(animation ? true : false);
    }
    return AParam(false);
}

AParam AActiveUnit::PlayAnimInstant(const AParams& params)
{
    unsigned int id;
    if (m_pAnimatableObject)
    {
        OBJECT_ANIM_STATES state = static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()));
        if (m_pAnimatableObject->GetAnimationID(state, params.GetParam(1).GetString(), id) == true)
        {
            const AAnimationRef* animation = m_pAnimatableObject->PlayAnimExplicitInstant(
                state, id, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP,
                params.GetParam(2).GetBool(), AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false);
            return AParam(animation ? true : false);
        }
    }
    return AParam(false);
}

AParam AActiveUnit::PlayAnimInstantRandom(const AParams& params)
{
    unsigned int id;
    if (m_pAnimatableObject)
    {
        OBJECT_ANIM_STATES state = static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()));
        if (m_pAnimatableObject->GetRandomAnimationID(state, params.GetParam(1).GetString(), id) == true)
        {
            const AAnimationRef* animation = m_pAnimatableObject->PlayAnimExplicitInstant(
                state, id, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP,
                params.GetParam(2).GetBool(), AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false);
            return AParam(animation ? true : false);
        }
    }
    return AParam(false);
}

AParam AActiveUnit::PlayAnimTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsA(AVisibleUnit::m_sClass) == true)
    {
        AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
        if (object)
        {
            OBJECT_ANIM_STATES state = static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString()));
            const AAnimationRef* animation = object->PlayAnimExplicit(
                state, params.GetParam(1).GetString(), AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED,
                AAnimationRef::DEFAULT_ANIM_LOOP, params.GetParam(2).GetBool(), AAnimationRef::DEFAULT_ANIM_PRIORITY,
                AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START,
                AAnimationRef::DEFAULT_ANIM_END);
            return AParam(animation ? true : false);
        }
    }
    return AParam(false);
}

AParam AActiveUnit::StopVehicleTarget(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit->GetUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (target->IsVehicle() == true)
    {
        ASafariSteer* steer = static_cast<ASafariSteer*>(target->m_pSteer);
        if (params.GetParam(0).GetBool() == true)
        {
            steer->StopSteer();
        }
        else
        {
            steer->StartSteer();
        }
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::KillHuman(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit->GetUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (target->IsHuman() && !target->IsUnitInBuilding())
    {
        SendEnclosureEvent("kill_human");
        target->HurtUnit(DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(1), this);
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::ControlHuman(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit->GetUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (target->IsHuman() && !target->IsUnitInBuilding() && !IsLineToUnitObstructed(*target))
    {
        if (!target->ChooseUnitToDie(this))
        {
            return AParam(false);
        }
        AUnit::MakePanicRegion(this, 50.0f);
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::PushTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(true);
    }
    float speed = m_pSteer->GetSpeed();
    Toshi::TMath::Clip(speed, 1.5f, 3.5f);
    Toshi::TVector3 direction;
    direction = m_pSteer->GetMovementDir();
    direction.Multiply(speed);
    return AParam(target->m_pSteer->Imp_Command_SetPushed(direction, -speed + -s_fPushForce));
}

AParam AActiveUnit::SetFenceExclusion(const AParams& params)
{
    bool changed = true;
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit->GetUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (params.GetParam(0).GetBool() == true)
    {
        if (m_uiActiveFlags & 0x800)
        {
            m_uiActiveFlags &= ~0x800;
        }
        else
        {
            changed = false;
        }
    }
    else
    {
        m_uiActiveFlags |= 0x800;
    }
    if (changed == true)
    {
        AParkManager::GetWallManager()->SetFenceExclusionZone(*target, params.GetParam(0).GetBool());
    }
    return AParam(false);
}

AParam AActiveUnit::SetTargetFSM(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (m_oTargetedUnit->GetUnit() && !m_oTargetedUnit->GetUnit()->IsA(AActiveUnit::m_sClass))
    {
        return AParam(false);
    }
    AActiveUnit* target = static_cast<AActiveUnit*>(m_oTargetedUnit->GetUnit());
    if (!target)
    {
        return AParam(false);
    }
    if (target->m_pBehaviour)
    {
        target->m_pBehaviour->RunMachine(static_cast<const AFSM*>(params.GetParam(0).GetVoidPtr()));
    }
    return AParam(true);
}

AParam AActiveUnit::IsTargetFSMRunning(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (m_oTargetedUnit->GetUnit() && !m_oTargetedUnit->GetUnit()->IsA(AActiveUnit::m_sClass))
    {
        return AParam(false);
    }
    AActiveUnit* target = static_cast<AActiveUnit*>(m_oTargetedUnit->GetUnit());
    if (!target)
    {
        return AParam(false);
    }
    if (target->m_pBehaviour)
    {
        return AParam(target->m_pBehaviour->GetRunningMachine() == params.GetParam(0).GetVoidPtr());
    }
    return AParam(false);
}

AParam AActiveUnit::CanGrabTarget(const AParams& params)
{
    if (m_oTargetedUnit.IsValid() && m_oTargetedUnit->GetUnit())
    {
        if (m_oTargetedUnit->GetUnit()->IsHuman() == true && !m_oTargetedUnit->GetUnit()->IsUnitAttached())
        {
            return AParam(true);
        }
        if (m_oTargetedUnit->GetUnit()->IsActiveUnit() == true)
        {
            AActiveUnit* target = static_cast<AActiveUnit*>(m_oTargetedUnit->GetUnit());
            if (target && (target->m_iSteerEffect == 0 || (params.GetParam(0).GetBool() == true && target->m_iSteerEffect == 5)))
            {
                return AParam(true);
            }
        }
    }
    return AParam(false);
}

AParam AActiveUnit::CanNuzzleTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsActiveUnit())
    {
        return AParam(false);
    }
    AActiveUnit* unit = static_cast<AActiveUnit*>(target);
    if (unit->IsLatchedOn() == true)
    {
        if (unit->m_ucDrive != ADrivesEnumeration::DRIVE_SOCIAL)
        {
            return AParam(false);
        }
        if (!unit->GetAnimatableObject()->IsAutoMovementBlendOn())
        {
            return AParam(false);
        }
        return AParam(true);
    }
    return AParam(false);
}

// Takes the target into the mouth
AParam AActiveUnit::AttachTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
    if (!object)
    {
        return AParam(false);
    }
    object->AttachToUnit(m_pAnimatableObject, m_pAnimatableObject->GetLocatorSet()->GetLocator(s_sMouthLocator), 0);
    m_pSteer->IsA(ACreatureSteer::m_sClass);
    object->StopAllUserAnimations(false);
    object->SetAutoMovementBlending(false);
    target->SetUnitIsAttached(true);
    return AParam(false);
}

AParam AActiveUnit::DetachTarget(const AParams&)
{
    if (m_pSteer->IsA(ACreatureSteer::m_sClass) == true)
    {
        static_cast<ACreatureSteer*>(m_pSteer)->m_uiSteerFlags &= ~0x2000;
    }
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
    if (!object)
    {
        return AParam(false);
    }
    if (object->DetachFromUnit(m_pAnimatableObject) == true)
    {
        target->SetUnitIsAttached(false);
    }
    return AParam(true);
}

// The third letter of a medium fence's type name is '2'
AParam AActiveUnit::IsTargetMedFence(const AParams&)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    if (!m_oTargetedUnit->GetUnit())
    {
        return AParam(false);
    }
    Toshi::TCString name(m_oTargetedUnit->GetUnit()->GetTypeInfo()->GetTypeName().GetCString().GetString(0));
    if (name.Length() > 3 && name.GetString(0)[2] == '2')
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::SetFlockHungerNeed(const AParams& params)
{
    AFlock* flock = GetFlock();
    if (flock)
    {
        bool changed = false;
        if (params.GetParam(0).GetBool() == true)
        {
            if (!IsEnraged() && !(m_uiActiveFlags & 0x4000))
            {
                m_uiActiveFlags |= 0x4000;
                changed = true;
                if (flock->GetNeedCount() == 0)
                {
                    AUnit* target = GetTargetedUnit();
                    if (target)
                    {
                        flock->SetFlockTarget(target->GetUID());
                    }
                }
            }
        }
        else if (m_uiActiveFlags & 0x4000)
        {
            m_uiActiveFlags &= ~0x4000;
            changed = true;
        }
        if (changed == true)
        {
            flock->SetFlockNeed(1, params.GetParam(0).GetBool());
        }
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::UpdateDeltaTraitVariable(const AParams& params)
{
    int variable = GetVarIndex(params.GetParam(0).GetString());
    int trait = GetTraitIndex(params.GetParam(1).GetString());
    bool increase = params.GetParam(2).GetBool() ? true : false;
    if (variable < 0 || trait < 0)
    {
        return AParam(false);
    }
    if (increase)
    {
        m_afVar[variable] = Toshi::TMath::IncrMaxf(m_afVar[variable], m_pfTraits[trait] * m_unkB4, 1.0f);
    }
    else
    {
        m_afVar[variable] = Toshi::TMath::DecrMinf(m_afVar[variable], -m_unkB4 * m_pfTraits[trait], 0.0f);
    }
    return AParam(true);
}

AParam AActiveUnit::CanJoinTargetFlock(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!IsPlaymate(target->GetUnitFlagID()))
    {
        return AParam(false);
    }
    if (target->IsUnitDead() == true)
    {
        return AParam(false);
    }
    if (!static_cast<AActiveUnit*>(target)->GetFlock())
    {
        return AParam(true);
    }
    if (!static_cast<AActiveUnit*>(target)->GetFlock()->IsFlockFull())
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AActiveUnit::CanLatchTarget(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsA(AVisibleUnit::m_sClass) == true)
    {
        AAnimatableObject* object = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
        if (!object)
        {
            return AParam(false);
        }
        if (!object->GetLocatorSet()->GetFlags(1))
        {
            return AParam(false);
        }
        if (target->IsVehicle() == true)
        {
            return AParam(false);
        }
        if (object->GetLocatorSet()->GetNumFreeLocators() > 0)
        {
            return AParam(true);
        }
    }
    return AParam(false);
}

AParam AActiveUnit::PreGrabTarget(const AParams&)
{
    AParams none;
    AActiveUnit* target = static_cast<AActiveUnit*>(GetTargetedUnit());
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsActiveUnit())
    {
        return AParam(false);
    }
    SetTargetToSlave(none);
    target->m_iSteerEffect = 5;
    target->m_pSteer->Imp_StartSteeringEffect();
    target->m_oTargetedUnit = m_oProxy;
    target->LeaveFlock();
    return AParam(false);
}

AParam AActiveUnit::FaceTargetLocator(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    ALocator* locator = static_cast<AVisibleUnit*>(target)->GetAnimatableObject()->GetLocatorSet()->GetLocator(params.GetParam(0).GetString());
    if (!locator)
    {
        return FaceTarget(AParams());
    }
    Toshi::TVector3 direction;
    locator->GetTranslate(direction);
    Toshi::TVector3 position = m_pSteer->GetPosition();
    direction.Subtract(position);
    direction.y = 0.0f;
    direction.Normalise();
    m_pSteer->Imp_Command_FaceDirection(direction);
    return AParam(true);
}

AParam AActiveUnit::SetTargetToSlave(const AParams&)
{
    AParams none;
    AActiveUnit* target = static_cast<AActiveUnit*>(GetTargetedUnit());
    if (!target)
    {
        return AParam(true);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(true);
    }
    target->m_pAnimatableObject->SeekEnd();
    if (target->m_uiUnitFlags & UNITFLAG_ACTIVEUNIT)
    {
        target->ReleaseTarget(none);
        target->m_pBehaviour->ClearLookFSM();
        target->m_uiActiveFlags &= ~0x2;
        target->m_pBehaviour->ForceBehaviour(0x13);
        target->DeleteAllCommands(none);
        target->m_oDirectives.NewDirective(0xC);
        target->SetCommandMode();
    }
    target->m_pAnimatableObject->StopAllUserAnimations(false);
    target->m_pAnimatableObject->SetAutoMovementBlending(false);
    target->m_pSteer->Imp_Command_StandStill();
    return AParam(true);
}

AParam AActiveUnit::GrabTarget(const AParams&)
{
    AParams none;
    AActiveUnit* target = static_cast<AActiveUnit*>(GetTargetedUnit());
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsActiveUnit())
    {
        return AParam(false);
    }
    if (target->m_pAnimatableObject)
    {
        SetTargetToSlave(none);
        target->m_iSteerEffect = 4;
        target->m_pSteer->Imp_StartSteeringEffect();
        if (target->m_pAttachLocator)
        {
            target->m_pAttachLocator->ReleaseLocator();
            target->m_pAttachLocator = 0;
        }
        target->m_pAttachLocator = m_pAnimatableObject->GetLocatorSet()->GetLocator(s_sMouthLocator);
        target->m_pAnimatableObject->AttachToUnit(m_pAnimatableObject, target->m_pAttachLocator, 0);
        target->m_oTargetedUnit = m_oProxy;
        m_pSteer->IsA(ACreatureSteer::m_sClass);
        target->m_pAnimatableObject->StopAllUserAnimations(false);
        target->m_pAnimatableObject->SetAutoMovementBlending(false);
        target->LeaveFlock();
        return AParam(false);
    }
    return AParam(false);
}

AParam AActiveUnit::ReleaseTarget(const AParams&)
{
    AParams none;
    if (m_pSteer->IsA(ACreatureSteer::m_sClass) == true)
    {
        static_cast<ACreatureSteer*>(m_pSteer)->SetNoAvoidanceSteer(false);
    }
    AActiveUnit* target = static_cast<AActiveUnit*>(GetTargetedUnit());
    if (!target)
    {
        return AParam(false);
    }
    if (!target->IsA(AVisibleUnit::m_sClass))
    {
        return AParam(false);
    }
    if (target->GetAnimatableObject())
    {
        if (target->IsActiveUnit() == true)
        {
            if (target->GetTargetedUnit() != this)
            {
                return AParam(false);
            }
            if (target->m_iSteerEffect == 4)
            {
                if (target->GetAnimatableObject()->DetachFromUnit(m_pAnimatableObject) == true)
                {
                    target->HurtUnit(AUnit::DAMAGE_INFINITE, static_cast<UnitHurtType>(1), this);
                    target->m_iSteerEffect = 3;
                    target->m_unk154 = Toshi::TVector3::VEC_ZERO;
                    if (target->m_pAttachLocator)
                    {
                        target->m_pAttachLocator->ReleaseLocator();
                        target->m_pAttachLocator = 0;
                    }
                    if (target->m_pBehaviour)
                    {
                        AParams slaveParams;
                        AUnitBehaviourMgr* behaviourManager = m_pUnitManager->GetBehaviourManager();
                        SetTargetToSlave(slaveParams);
                        AFSM* machine = behaviourManager->GetFSM("FallOver");
                        if (machine)
                        {
                            target->m_pBehaviour->RunMachine(machine);
                        }
                    }
                }
                return AParam(true);
            }
            if (target->m_iSteerEffect == 5)
            {
                target->m_iSteerEffect = 0;
                target->DeleteAllCommands(none);
            }
            target->SetSize(1.0f);
        }
        return AParam(false);
    }
    return AParam(false);
}

bool AActiveUnit::OnCreate()
{
    RegisterBehaviourFunctions();
    AUnitBehaviourMgr* behaviourManager = AUnitManager::GetUnitManager()->GetBehaviourManager();
    behaviourManager->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/GenFSM/LookProx.fsm"), Toshi::TCString("LookProximity"));
    behaviourManager->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/GenFSM/LookTrgt.fsm"), Toshi::TCString("LookTarget"));
    behaviourManager->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/GenFSM/LookRand.fsm"), Toshi::TCString("LookRandom"));
    OnLoadBehaviour();
    LoadBaseDriveRates();
    m_pUnitManager->GetUnitIcons()->AddIcon(m_uiUID, true);
    return AVisibleUnit::OnCreate();
}

void __stdcall AActiveUnit::PreCacheGenericBehaviours()
{
    AUnitBehaviourMgr* behaviourManager = AUnitManager::GetUnitManager()->GetBehaviourManager();
    Toshi::TCString path("");
    RegisterBehaviourFunctions();
    behaviourManager->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/GenFSM/LookProx.fsm"), Toshi::TCString("LookProximity"));
    behaviourManager->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/GenFSM/LookTrgt.fsm"), Toshi::TCString("LookTarget"));
    behaviourManager->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/GenFSM/LookRand.fsm"), Toshi::TCString("LookRandom"));
    for (int i = 0; i < 2; i++)
    {
        LoadGenericBehaviours(static_cast<EGENERIC_BEHAVIOUR_TYPES>(i), path);
    }
}

// Prints the strings of the parameters when this unit is the selected one. A backslash and the letter after it stand for a control character
AParam AActiveUnit::Print(const AParams& params)
{
    AUnit* unit = AParkManager::GetUnitSelection()->GetSelectedUnit();
    if (unit && unit->GetUID() == GetUID())
    {
        for (int i = 0; i < params.NumParams(); i++)
        {
            switch (params.GetParam(i).GetType())
            {
            case PARAM_TYPE_NONE:
            case PARAM_TYPE_BOOL:
            case PARAM_TYPE_INT:
            case PARAM_TYPE_FLOAT:
            case PARAM_TYPE_VECTOR2:
            case PARAM_TYPE_VECTOR3:
            case PARAM_TYPE_VECTOR4:
                break;
            case PARAM_TYPE_STRING:
            {
                Toshi::TCString& text = const_cast<Toshi::TCString&>(params.GetParam(i).GetString());
                for (int j = 0; j < text.Length() - 1; j++)
                {
                    if (text[j] == '\\')
                    {
                        text[j] = ' ';
                        j++;
                        if (text[j] == 'n')
                        {
                            text[j] = '\n';
                        }
                        else if (text[j] == 't')
                        {
                            text[j] = '\t';
                        }
                        else if (text[j] == '\\')
                        {
                            text[j] = '\\';
                        }
                        else
                        {
                            text[j] = ' ';
                        }
                    }
                }
                params.GetParam(i).GetString().Print();
                break;
            }
            case PARAM_TYPE_WSTRING:
            case PARAM_TYPE_PCSTRING:
            case PARAM_TYPE_LSTRING:
            case PARAM_TYPE_VOIDPTR:
            case PARAM_TYPE_PARAMS:
            case PARAM_TYPE_UNK13:
                break;
            }
        }
    }
    return AParam();
}

AParam AActiveUnit::EatFromTree(const AParams& params)
{
    Toshi::TVector3 position = GetSteer().GetPosition();
    unsigned int amount = static_cast<unsigned int>(GetTrait(6) * 4.34783f);
    AParkManager::GetTreeManager()->ReduceDensity(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.z), amount);
    return AParam();
}

AParam AActiveUnit::IsInGrazeArea(const AParams& params)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    if (terrain && terrain->IsGrass(static_cast<unsigned int>(GetSteer().GetPosition().x), static_cast<unsigned int>(GetSteer().GetPosition().z)))
    {
        return AParam(true);
    }
    return AParam(false);
}
