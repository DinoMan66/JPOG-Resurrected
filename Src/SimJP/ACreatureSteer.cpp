// ACreatureSteer: ground steering of dinosaurs.
#include "ASteerManager.h"
#include "TMath.h"
#include "ACreatureSteer.h"
#include "TNewDelete.h"
#include "AUnitManager.h"
#include "AUnitHash.h"
#include "AUnit.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include <string.h>

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACreatureSteer)

void __stdcall ACreatureSteer::ToggleSteerLOG()
{
}

float ACreatureSteer::GetNHRMin() const
{
    return m_fNHRMin;
}

void ACreatureSteer::SetNHRMin(float value)
{
    m_fNHRMin = value;
}

float ACreatureSteer::GetTurnSpeedDampener() const
{
    return m_fTurnSpeedDampener;
}

void ACreatureSteer::SetTurnSpeedDampener(float value)
{
    m_fTurnSpeedDampener = value;
}

float ACreatureSteer::GetFieldWeight() const
{
    return m_fFieldWeight;
}

void ACreatureSteer::SetFieldWeight(float value)
{
    m_fFieldWeight = value;
}

float ACreatureSteer::GetPlanStaightening() const
{
    return m_fPlanStraightening;
}

void ACreatureSteer::SetPlanStaightening(float value)
{
    m_fPlanStraightening = value;
}

float ACreatureSteer::GetPathStraightening() const
{
    return m_fPathStraightening;
}

void ACreatureSteer::SetPathStraightening(float value)
{
    m_fPathStraightening = value;
}

void ACreatureSteer::SetSteerProcessing(bool enable)
{
    if (!enable)
    {
        m_uiSteerFlags |= 0x40000;
    }
    else
    {
        m_uiSteerFlags &= ~0x40000;
    }
}

unsigned int ACreatureSteer::GetLevel() const
{
    return m_uiLevel;
}

void ACreatureSteer::SetLevel(unsigned int level)
{
    m_uiLevel = level;
}

float ACreatureSteer::GetRadius()
{
    switch (m_eVehicleType)
    {
    case 0:
        return m_pTraits->m_unk04;
    case 1:
        return m_pTraits->m_unk04 + m_pTraits->m_unk08;
    }
    return 0.0f;
}

void ACreatureSteer::ClearSteerStuck()
{
    m_uiSteerFlags &= ~0x20000;
}

bool ACreatureSteer::GetSteerStuck() const
{
    if ((m_uiSteerFlags & 0x20000) != 0)
    {
        return true;
    }
    return false;
}

void ACreatureSteer::SetAngularSpeed(float)
{
    m_fAngularVelocity = 0.0f;
}

bool ACreatureSteer::CollisionOccured(AUnit&, Toshi::TVector3&, bool&)
{
    return true;
}

Toshi::TVector3& ACreatureSteer::GetTargetPosition()
{
    return m_oTargetPosition;
}

float ACreatureSteer::GetMaxSpeed()
{
    return m_pTraits->m_unk20 * m_fSpeedModifier;
}

unsigned char ACreatureSteer::GetObstructFlags()
{
    return m_ucObstructFlags;
}

const ASteerTraits& ACreatureSteer::GetTraits()
{
    return *m_pTraits;
}

void ACreatureSteer::SetSpeed(float speed)
{
    m_fDesiredSpeed = speed;
    m_fSpeed = speed;
}

Toshi::TVector3 ACreatureSteer::GetMovementDir()
{
    return m_oFacing.GetVector3XZ();
}

Toshi::TVector3 ACreatureSteer::GetVelocity()
{
    Toshi::TVector3 velocity;
    GetVelocity(velocity);
    return velocity;
}

Toshi::TVector3 ACreatureSteer::GetFacingDir()
{
    return m_oFacing.GetVector3XZ();
}

Toshi::TVector3 ACreatureSteer::GetPosition()
{
    return m_oPosition;
}

void ACreatureSteer::SetFacingDir(Toshi::TVector3& direction)
{
    Toshi::TVector2 facing(direction.x, direction.z);
    m_oDesiredFacing = facing;
    m_oFacing = facing;
}

void ACreatureSteer::SetPosition(Toshi::TVector3& position)
{
    m_oPosition = m_oPreviousPosition = position;
}

void ACreatureSteer::GetFacingDir(Toshi::TVector3& direction)
{
    direction = m_oFacing.GetVector3XZ();
}

void ACreatureSteer::GetPosition(Toshi::TVector3& position)
{
    position = m_oPosition;
}

void ACreatureSteer::ValidatePosition(const Toshi::TVector3&, const Toshi::TVector3&)
{
}

void ACreatureSteer::SetVehicleType(ASteerType type)
{
    m_eVehicleType = type;
}

ASteer::ASteerType ACreatureSteer::GetVehicleType()
{
    return m_eVehicleType;
}

void ACreatureSteer::SetDesiredSpeed(float speed)
{
    m_fDesiredSpeed = speed;
}

float ACreatureSteer::GetSpeedFromModifier(float modifier)
{
    return modifier * m_pTraits->m_unk20;
}

void ACreatureSteer::GetMovementDir(Toshi::TVector3& direction)
{
    direction = m_oFacing.GetVector3XZ();
}

float ACreatureSteer::GetAngularVelocity()
{
    return m_fAngularVelocity;
}

float ACreatureSteer::GetSpeed()
{
    return m_fSpeed;
}

void ACreatureSteer::PostDeserialiseLink()
{
}

bool ACreatureSteer::IsAvoidanceSteer()
{
    if ((m_uiSteerFlags & 0x2000) != 0)
    {
        return false;
    }
    return true;
}

void ACreatureSteer::ResetCommandFlags()
{
    m_uiSteerFlags &= ~0x81c;
}

void ACreatureSteer::Imp_SetLockToGround(bool lock)
{
    if (lock)
    {
        m_uiSteerFlags &= ~0x10000;
    }
    else
    {
        m_uiSteerFlags |= 0x10000;
    }
}

void ACreatureSteer::Imp_StopSteeringEffect()
{
    m_uiSteerFlags &= ~0x1000;
}

void ACreatureSteer::Imp_StartSteeringEffect()
{
    m_uiSteerFlags |= 0x1000;
}

void ACreatureSteer::Imp_SetFacing(const Toshi::TVector3& direction)
{
    Toshi::TVector2 facing(direction.x, direction.z);
    m_oFacing = facing;
    m_oDesiredFacing = facing;
}

void ACreatureSteer::Imp_ClearTarget()
{
    m_uiSteerFlags |= 0x4;
}

void ACreatureSteer::Imp_Draw()
{
}

int ACreatureSteer::Imp_GetMaxLOD() const
{
    return 0;
}

void ACreatureSteer::Imp_ChangedLOD(int)
{
}

bool ACreatureSteer::Imp_Command_None()
{
    ResetCommandFlags();
    m_iSteerState = 0;
    Imp_ClearTarget();
    return true;
}

bool ACreatureSteer::Imp_Command_StandStill()
{
    m_iSteerState = 3;
    ResetCommandFlags();
    return true;
}

bool ACreatureSteer::Imp_HasArrived() const
{
    if ((m_uiSteerFlags & 0x4) != 0)
    {
        return true;
    }
    return false;
}

bool ACreatureSteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool ACreatureSteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool ACreatureSteer::Imp_Command_SeekRandomly()
{
    return false;
}

void ACreatureSteer::SetFlagsConditionally(unsigned int flags, bool set)
{
    if (set)
    {
        m_uiSteerFlags |= flags;
    }
    else
    {
        m_uiSteerFlags &= ~flags;
    }
}

bool ACreatureSteer::IsFlags(unsigned int flags) const
{
    if ((m_uiSteerFlags & flags) != 0)
    {
        return true;
    }
    return false;
}

void ACreatureSteer::ClearFlags(unsigned int flags)
{
    m_uiSteerFlags &= ~flags;
}

void ACreatureSteer::SetFlags(unsigned int flags)
{
    m_uiSteerFlags |= flags;
}

void ACreatureSteer::DiscardCurrentPath()
{
    ASteerManager::GetSteerManager()->DiscardPath(&m_oPath);
}

void __stdcall ACreatureSteer::ClearCreaturePaths(const Toshi::TVector3& position, float radius)
{
    unsigned int count;
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(position, radius, count, false, 0x3C, false, 0);
    for (int i = 0; i < static_cast<int>(count); i++)
    {
        AUnit* unit = units[i].m_pUnit;
        if (unit && unit->IsDying() != true && unit->GetSteer().IsA(ACreatureSteer::m_sClass) == true)
        {
            ACreatureSteer* steer = static_cast<ACreatureSteer*>(&units[i].m_pUnit->GetSteer());
            ASteerManager::GetSteerManager()->DiscardPath(&steer->m_oPath);
        }
    }
}

// Takes the movement over from the steering that the unit had before.
bool ACreatureSteer::Imp_Create(ASteer& other, int lod)
{
    m_iSteerState = 3;
    m_unkD0 = 15.0f;
    m_uiSteerFlags |= 5;
    if (other.IsA(ACreatureSteer::m_sClass))
    {
        // everything from m_oPreviousPosition to m_unk98
        memcpy(&m_oPreviousPosition, &static_cast<ACreatureSteer&>(other).m_oPreviousPosition, 0x44);
    }
    else
    {
        m_oPreviousPosition = other.GetPosition();
        m_oPosition = m_oPreviousPosition;
        m_oDesiredFacing.SetXZFromVector3(other.GetFacingDir());
        m_oFacing = m_oDesiredFacing;
        m_fSpeed = other.GetSpeed();
        m_fAngularVelocity = 0.0f;
        m_fDesiredSpeed = 0.0f;
        m_unk90 = 0.0f;
        m_pTraits = const_cast<ASteerTraits*>(&other.GetTraits());
        m_unk8C = m_pTraits->m_unk10;
        AParkManager::GetTerrain()->GetLODHeightWithOffset(m_oPosition);
    }
    return true;
}

bool ACreatureSteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod)
{
    m_iSteerState = 3;
    m_unkD0 = 15.0f;
    m_uiSteerFlags |= 5;
    m_oPreviousPosition = position;
    m_oPosition = m_oPreviousPosition;
    m_oFacing = Toshi::TVector2(0.0f, 1.0f);
    m_oDesiredFacing = m_oFacing;
    m_fSpeed = 0.0f;
    m_fAngularVelocity = 0.0f;
    m_fDesiredSpeed = 0.0f;
    m_unk90 = 0.0f;
    m_unk8C = traits.m_unk10;
    m_unk94 = Toshi::TMath::MINFLOAT;
    m_unk98 = m_unk94;
    m_pTraits = const_cast<ASteerTraits*>(&traits);
    return true;
}
