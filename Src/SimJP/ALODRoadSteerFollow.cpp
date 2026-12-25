// ALODRoadSteer: following the road.
#include "ALODRoadSteer.h"
#include "ARegisteredClasses.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "ARoadNetwork.h"
#include "ARoadPath.h"
#include "ARoadPoint.h"
#include "ARoadSegment.h"
#include "ASteer.h"
#include "AUnit.h"
#include "AUnitBuilding.h"
#include "TNewDelete.h"

bool ALODRoadSteer::CancelSteerInteraction()
{
    if (m_pSteerInteraction != 0)
    {
        m_pSteerInteraction = 0;
        if (m_pRoadSegment && m_pRoadPoint)
        {
            SeekRoadPoint(*m_pRoadSegment->GetOtherEnd(m_pRoadPoint));
        }
        static_cast<AActiveUnit*>(m_pUnitProxy->m_pUnit)->GetAnimatableObject()->SetAutoBlend(true);
        return true;
    }
    return false;
}

bool ALODRoadSteer::Imp_Command_WanderPathfindingSpecific()
{
    if (m_pRoadPoint)
    {
        m_oTargetUnit = 0;
        if (m_pRoadSegment)
        {
            DecrementSegmentPopulation(m_pRoadSegment);
        }
        m_pRoadSegment = m_pRoadPoint->GetRandomNonFullSegment(m_pRoadSegment, false);
        if (m_pRoadSegment)
        {
            IncrementSegmentPopulation(m_pRoadSegment);
            SeekRoadPoint(*m_pRoadSegment->GetOtherEnd(m_pRoadPoint));
        }
        return true;
    }
    return false;
}

bool ALODRoadSteer::Imp_Command_SetTargetRoadSegment(ARoadSegment& roadSegment)
{
    m_oTargetUnit = 0;
    if (m_pRoadSegment)
    {
        DecrementSegmentPopulation(m_pRoadSegment);
    }
    m_pRoadSegment = &roadSegment;
    IncrementSegmentPopulation(&roadSegment);
    SeekRoadPoint(*m_pRoadSegment->GetOtherEnd(m_pRoadPoint));
    return true;
}

bool ALODRoadSteer::Imp_Command_SetTargetBuilding(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type)
{
    if (m_pRoadPoint)
    {
        const ARoadPoint* roadPoint = building.GetRoadPointForNetwork(type);
        if (roadPoint)
        {
            m_pRoadPath = new ARoadPath();
            if (!m_pRoadPath->Initialise(*m_pRoadPoint, *roadPoint))
            {
                delete m_pRoadPath;
                m_pRoadPath = 0;
                return false;
            }
            m_oTargetUnit = building.m_oProxy;
            bool following = ProcessFollowPathNext(true);
            if (!following)
            {
                m_oTargetUnit = 0;
            }
            return following;
        }
    }
    return false;
}

void ALODRoadSteer::Imp_ChangedLOD(int lod)
{
    const Toshi::TClass* kinematicsClass = lod == 0 ? &scm_rKinematicsLOD_0 : &scm_rKinematicsLOD_1;
    if (kinematicsClass != &m_pKinematics->GetClass())
    {
        ASteerKinematics* kinematics = static_cast<ASteerKinematics*>(kinematicsClass->CreateObject());
        kinematics->Create(*this);
        delete m_pKinematics;
        m_pKinematics = kinematics;
    }
}

void ALODRoadSteer::Imp_ClearTarget()
{
    m_oTargetUnit = 0;
    Arrive();
}

bool ALODRoadSteer::Imp_SetPosition(const Toshi::TVector3& position)
{
    m_pRoadPoint = ARoadNetwork::GetRoadNetwork()->GetClosestRoadPoint(position, 20.0f);
    if (m_pRoadPoint == 0)
    {
        return m_pKinematics->SetPosition(position);
    }
    const ARoadPoint::RoadPosition& roadPosition = m_pRoadPoint->GetPosition();
    return m_pKinematics->SetPosition(Toshi::TVector3(static_cast<float>(roadPosition.m_sX), 0.0f, static_cast<float>(roadPosition.m_sY)));
}

void ALODRoadSteer::Imp_RoadSegmentInvalidated(const ARoadSegment* roadSegment)
{
    if (m_pRoadSegment == roadSegment)
    {
        bool following = m_pRoadPath != 0;
        DecrementSegmentPopulation(m_pRoadSegment);
        m_pRoadSegment = 0;
        if (m_pRoadPoint && (m_pRoadPoint->m_ucFlags & 2))
        {
            m_pRoadPoint = 0;
        }
        Arrive();
        if (following)
        {
            PathBroken(false);
        }
    }
}

void ALODRoadSteer::Imp_RoadPointInvalidated(const ARoadPoint* roadPoint)
{
    bool broken = m_pRoadPath && m_pRoadPath->DoesContainRoadPoint(roadPoint);
    if (roadPoint == m_pRoadPoint)
    {
        if (m_pRoadPath)
        {
            broken = true;
        }
        m_pRoadPoint = 0;
        if (m_pRoadSegment)
        {
            DecrementSegmentPopulation(m_pRoadSegment);
            m_pRoadSegment = 0;
        }
        Arrive();
    }
    if (broken)
    {
        PathBroken(false);
    }
}

void ALODRoadSteer::ProcessWanderNext()
{
    if (m_pRoadSegment)
    {
        m_pRoadPoint = m_pRoadSegment->GetOtherEnd(m_pRoadPoint);
        if (IsDecisionPoint(*m_pRoadPoint) == true)
        {
            Arrive();
        }
        else
        {
            Imp_Command_WanderPathfindingSpecific();
        }
    }
    else
    {
        Imp_Command_WanderPathfindingSpecific();
    }
}

bool ALODRoadSteer::ProcessFollowPathNext(bool starting)
{
    m_pRoadPoint = m_pRoadPath->GetCurrentRoadPoint();
    if (m_pRoadPath->Pop())
    {
        delete m_pRoadPath;
        m_pRoadPath = 0;
        Arrive();
    }
    else
    {
        const ARoadPoint* next = m_pRoadPath->GetCurrentRoadPoint();
        if (m_pRoadSegment)
        {
            DecrementSegmentPopulation(m_pRoadSegment);
        }
        m_pRoadSegment = m_pRoadPoint->GetSegmentForRoadPoint(next);
        if (!m_pRoadSegment || m_pRoadSegment->IsFull())
        {
            m_pRoadSegment = 0;
            PathBroken(starting);
            return false;
        }
        IncrementSegmentPopulation(m_pRoadSegment);
        SeekRoadPoint(*next);
    }
    return true;
}

void ALODRoadSteer::Arrive()
{
    m_ucFlags |= 1;
    m_pKinematics->SetDesiredSpeed(0.0f);
    if (m_pRoadPath)
    {
        delete m_pRoadPath;
        m_pRoadPath = 0;
    }
}

bool __stdcall ALODRoadSteer::IsDecisionPoint(const ARoadPoint& roadPoint)
{
    if (roadPoint.GetNumSegments() <= 2)
    {
        return roadPoint.m_pIntersection && roadPoint.m_pIntersection->GetNumBuildings() > 0;
    }
    return true;
}
