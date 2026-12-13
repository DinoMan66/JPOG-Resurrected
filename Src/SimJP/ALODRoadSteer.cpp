// ALODRoadSteer: reduced-detail steering that follows the road network.
#include "ALODRoadSteer.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "ARoadSegment.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALODRoadSteer)

AUnit* ALODRoadSteer::GetTargetedUnit() const
{
    return m_oTargetUnit.Get() != 0 ? m_oTargetUnit.Get()->m_pUnit : 0;
}

ASteerInteraction* ALODRoadSteer::GetCurrentSteerInteraction()
{
    return m_pSteerInteraction;
}

bool ALODRoadSteer::DoesSupportSteerInteraction()
{
    return true;
}

void ALODRoadSteer::PostDeserialiseLink()
{
}

bool ALODRoadSteer::Imp_HasArrived() const
{
    if ((m_ucFlags & 0x1) == 0)
    {
        return false;
    }
    if (m_pSteerInteraction == 0)
    {
        return true;
    }
    return false;
}

const ARoadPoint* ALODRoadSteer::Imp_GetNextRoadPoint() const
{
    if (m_pRoadPoint != 0 && m_pRoadSegment != 0)
    {
        return m_pRoadSegment->GetOtherEnd(m_pRoadPoint);
    }
    return 0;
}

const ARoadSegment* ALODRoadSteer::Imp_GetCurrentRoadSegment() const
{
    return m_pRoadSegment;
}

const ARoadPoint* ALODRoadSteer::Imp_GetCurrentRoadPoint() const
{
    return m_pRoadPoint;
}

void ALODRoadSteer::Imp_SetFacing(const Toshi::TVector3& facing)
{
    m_pKinematics->SetFacing(facing);
}

bool ALODRoadSteer::Imp_Command_ConnectToRoadNetwork(ARoadPoint& roadPoint)
{
    m_pRoadPoint = &roadPoint;
    f634cd0(&roadPoint);
    return true;
}

int ALODRoadSteer::Imp_GetMaxLOD() const
{
    return ms_iMaxLOD;
}

bool ALODRoadSteer::Imp_IsOnRoadSegment(const ARoadSegment& roadSegment) const
{
    return &roadSegment == m_pRoadSegment;
}

void ALODRoadSteer::Imp_StopSteeringEffect()
{
}

void ALODRoadSteer::Imp_StartSteeringEffect()
{
}

float ALODRoadSteer::Imp_GetCollisionRadius()
{
    return GetTraits().m_unk04;
}

void ALODRoadSteer::Imp_Draw()
{
}

bool ALODRoadSteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_None()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_StandStill()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_WanderLines()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*)
{
    return false;
}

const Toshi::TClass* ALODRoadSteer::GetKinematicsClassForLod(int lod)
{
    if (lod == 0)
    {
        return ms_pNearKinematicsClass;
    }
    return ms_pFarKinematicsClass;
}

void ALODRoadSteer::DecrementSegmentPopulation(ARoadSegment* segment)
{
    if (!(m_pUnitProxy->m_pUnit->m_uiUnitFlags & 0x4000))
        segment->m_ucUserCount--;
}

void ALODRoadSteer::IncrementSegmentPopulation(ARoadSegment* segment)
{
    if (!(m_pUnitProxy->m_pUnit->m_uiUnitFlags & 0x4000))
        segment->m_ucUserCount++;
}

ASteerKinematics* ALODRoadSteer::GetSteerKinematics()
{
    return m_pKinematics;
}
