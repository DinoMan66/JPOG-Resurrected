// ABuildingSteer: steering of a unit while it is inside a building.
#include "ABuildingSteer.h"
#include "AInteriorPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ABuildingSteer)

ASteerKinematics* ABuildingSteer::GetSteerKinematics()
{
    return m_pKinematics;
}

bool ABuildingSteer::DoesSupportSteerInteraction()
{
    return true;
}

ASteerInteraction* ABuildingSteer::GetCurrentSteerInteraction()
{
    return m_pSteerInteraction;
}

AUnitBuilding& ABuildingSteer::GetBuilding() const
{
    return *m_pBuilding;
}

const ARoadPoint* ABuildingSteer::GetExitRoadPoint() const
{
    return m_pExitRoadPoint;
}

AUnitBuilding* ABuildingSteer::Imp_GetCurrentlyInsideBuilding() const
{
    return m_pBuilding;
}

int ABuildingSteer::Imp_GetMaxLOD() const
{
    return ms_iMaxLOD;
}

void ABuildingSteer::Imp_StopSteeringEffect()
{
}

void ABuildingSteer::Imp_StartSteeringEffect()
{
}

float ABuildingSteer::Imp_GetCollisionRadius()
{
    return GetTraits().m_unk04;
}

void ABuildingSteer::Imp_Draw()
{
}

bool ABuildingSteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool ABuildingSteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool ABuildingSteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool ABuildingSteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool ABuildingSteer::Imp_Command_SetAvoidUnit(AUnit&, float, bool)
{
    return false;
}

bool ABuildingSteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool ABuildingSteer::Imp_Command_None()
{
    return false;
}

bool ABuildingSteer::Imp_Command_StandStill()
{
    return false;
}

bool ABuildingSteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool ABuildingSteer::Imp_Command_WanderLines()
{
    return false;
}

bool ABuildingSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*)
{
    return false;
}

bool ABuildingSteer::Imp_Command_WanderPathfindingSpecific()
{
    return false;
}

const ARoadPoint* ABuildingSteer::Imp_GetCurrentRoadPoint() const
{
    if (m_iState != 6)
    {
        return 0;
    }
    return m_pExitRoadPoint;
}

bool ABuildingSteer::Imp_IsInBuilding(const AUnit& building) const
{
    return m_pBuilding == &building;
}

void ABuildingSteer::Imp_SetFacing(const Toshi::TVector3& facing)
{
    m_pKinematics->SetFacing(facing);
}

bool ABuildingSteer::Imp_SetPosition(const Toshi::TVector3&)
{
    return false;
}

void ABuildingSteer::Imp_ClearTarget()
{
}

void ABuildingSteer::Imp_ChangedLOD(int)
{
}

bool ABuildingSteer::Imp_HasArrived() const
{
    return false;
}

bool ABuildingSteer::Imp_Create(ASteer&, int)
{
    return false;
}

const Toshi::TClass* ABuildingSteer::GetKinematicsClassForLod(int lod)
{
    if (lod == 0)
    {
        return ms_pNearKinematicsClass;
    }
    return ms_pFarKinematicsClass;
}

void ABuildingSteer::ProcessWander(float)
{
}

bool ABuildingSteer::Imp_Create(const ASteerTraits&, const Toshi::TVector3&, int)
{
    return false;
}

AInteriorNetworkNames::NetworkTypes ABuildingSteer::GetNetworkType()
{
    if (m_pInteriorPath)
        return m_pInteriorPath->GetNetworkType(*m_pBuilding);
    return static_cast<AInteriorNetworkNames::NetworkTypes>(0);
}
