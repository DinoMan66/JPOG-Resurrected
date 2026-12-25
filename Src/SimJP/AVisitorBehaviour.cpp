// AVisitorBehaviour: the behaviour of a visitor.
#include "AVisitorBehaviour.h"
#include "AVisitorTemptationRef.h"
#include "AVisitorInterface.h"
#include "AUnitComponent.h"
#include "AUnitBuilding.h"
#include "ASteer.h"
#include "ARoadPoint.h"

bool AVisitorBehaviour::Create()
{
    return true;
}

void AVisitorBehaviour::RoadPointInvalidated(ARoadPoint* roadPoint)
{
    if (roadPoint == m_apRoadPoints[0])
        m_apRoadPoints[0] = 0;
    if (roadPoint == m_apRoadPoints[1])
        m_apRoadPoints[1] = 0;
}

// What a visitor does at a road point: go into a building, or take one of the roads
void AVisitorBehaviour::ProcessTemptations(const ARoadPoint& roadPoint, ASteer& steer, AVisitorInterface& visitor)
{
    int numBuildings;
    int numRoads;
    if (roadPoint.m_pIntersection)
    {
        numRoads = 0;
        numBuildings = 0;
        roadPoint.m_pIntersection->GetDecisionTemptations(roadPoint, sm_aoBuildingDecisionTemptations, numBuildings, sm_aoRoadDecisionTemptations, numRoads);
    }
    else
    {
        numBuildings = 0;
        numRoads = 0;
    }
    AUnitBuilding* building = 0;
    AUnitComponent* component = 0;
    AInteriorNetworkNames::NetworkTypes networkType;
    if (!(visitor.m_usFlags & 0x1000))
    {
        CalculateBuildingTemptations(visitor, sm_aoBuildingDecisionTemptations, numBuildings, roadPoint, building, component, networkType);
    }
    if (building)
    {
        visitor.SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(8), true);
        building->UnitEnterBuildingFromRoad(visitor, networkType);
        return;
    }
    visitor.ConsiderLeavingPark();
    int road;
    CalculateRoadTemptations(visitor, sm_aoRoadDecisionTemptations, numRoads, steer.GetCurrentRoadSegment(), road);
    if (road < 0)
    {
        steer.Command_WanderPathfindingSpecific();
        return;
    }
    visitor.DecrementWanderRandomCount();
    ARoadSegment* segment = sm_aoRoadDecisionTemptations[road].GetRoadSegment();
    visitor.SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(8), false);
    steer.Command_SetTargetRoadSegment(*segment);
}

// At a road point: the buildings along every road that leaves it have their effect on the visitor
void AVisitorBehaviour::Update(float deltaTime, AVisitorInterface& visitor, ASteer& steer)
{
    if (steer.HasArrived())
    {
        const ARoadPoint* roadPoint = steer.GetCurrentRoadPoint();
        if (roadPoint != 0)
        {
            if (roadPoint->m_oSegments.Count() > 0)
            {
                ARoadSegmentRefNode* node = roadPoint->m_oSegments.Head();
                ARoadIntersection* intersection = roadPoint->m_pIntersection;
                bool more = true;
                while (more)
                {
                    if (intersection != 0)
                    {
                        int numBuildings = intersection->GetNumBuildings();
                        for (int i = 0; i < numBuildings; i++)
                        {
                            intersection->GetBuilding(i)->ApplyVisitorAtBuildingEffect(&visitor);
                        }
                    }
                    if (node == roadPoint->m_oSegments.End())
                    {
                        more = false;
                    }
                    else
                    {
                        intersection = node->m_pSegment->GetOtherEnd(roadPoint)->m_pIntersection;
                        if (node != 0)
                        {
                            node = node->Next();
                        }
                    }
                }
            }
            ProcessTemptations(*roadPoint, steer, visitor);
            m_apRoadPoints[1] = m_apRoadPoints[0];
            m_apRoadPoints[0] = const_cast<ARoadPoint*>(roadPoint);
        }
    }
}
