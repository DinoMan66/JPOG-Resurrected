// ABuildingSteer: steering of a unit while it is inside a building.
#include "ABuildingSteer.h"
#include "AUnitBuilding.h"
#include "AInteriorPath.h"
#include "AUnitManager.h"
#include "ARoadNetwork.h"
#include "ASaveData.h"
#include "TNewDelete.h"
#include "ARegisteredClasses.h"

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
        return &scm_rKinematicsLOD_0;
    }
    return &scm_rKinematicsLOD_1;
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
    if (m_oUserData.m_pCurrentPath)
        return m_oUserData.m_pCurrentPath->GetNetworkType(*m_pBuilding);
    return static_cast<AInteriorNetworkNames::NetworkTypes>(0);
}

bool ABuildingSteer::Serialise(ASaveData& data, AUnit& unit, int lod)
{
    AUnitManager* unitManager = AUnitManager::ms_pSingleton;
    ASteer::Serialise(data, unit, lod);
    SerialiseKinematics(data);
    unitManager->SerialiseUnitPtr(data, m_pBuilding);
    g_850058->SerialiseRoadPointPtr(data, m_pExitRoadPoint);
    data.PutValue("InteriorState", static_cast<unsigned char>(m_iState));
    data.StartSubSection("UserData");
    m_oUserData.Serialise(data, *m_pBuilding);
    data.EndSubSection("UserData");
    return true;
}

bool ABuildingSteer::AssignSteerInteraction(ASteerInteraction* interaction)
{
    // only one interaction at a time
    if (!m_pSteerInteraction)
    {
        m_pSteerInteraction = interaction;
        return true;
    }
    return false;
}

void ABuildingSteer::PostDeserialiseLink()
{
    AUnit* unit = m_pBuilding;
    AUnitManager::ms_pSingleton->PostDeserialiseLinkUnitPtr(unit);
    if (unit)
    {
        m_pBuilding = static_cast<AUnitBuilding*>(unit);
    }
    else
    {
        m_pBuilding = 0;
    }
    m_oUserData.PostDeserialiseLink(*m_pBuilding);
    if (m_iState == 3 || m_iState == 4)
    {
        m_oUserData.m_pCurrentPath->GetPathStartPosition(*m_pBuilding, m_oStartPosition, m_oStartDirection);
    }
}
