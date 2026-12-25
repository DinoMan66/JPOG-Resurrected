// ARoadIntersection: what a visitor who comes to it can choose from.
#include "ABuildingExit.h"
#include "ARoadPoint.h"
#include "ARoadSegment.h"
#include "AUnitBuilding.h"
#include "AVisitorTemptationRef.h"

void ARoadIntersection::GetDecisionTemptations(const ARoadPoint& point, AVisitorTemptationRef* const buildings, int& numBuildings,
                                               AVisitorTemptationRef* const roads, int& numRoads)
{
    numRoads = 0;
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = point.m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(point.m_oSegments.End()); ++it)
    {
        ARoadSegment* segment = it->m_pSegment;
        int distance;
        ARoadPoint* other = segment->GetOtherIntersection(point, distance);
        const AVisitorTemptation* temptation = 0;
        if (other && other->m_pIntersection)
        {
            temptation = other->m_pIntersection;
        }
        roads[numRoads].AssignRoadTemptation(temptation, segment, other, distance);
        numRoads++;
    }
    CheckForDestroyedBuildings();
    for (int i = 0; i < m_iNumBuildings; i++)
    {
        AUnitBuilding* building = GetBuilding(i);
        if (building->GetBuildingExitForRoad(point) && building->GetBuildingExitForRoad(point)->DoesHaveAnyInteriorLinks() == true)
        {
            buildings[numBuildings].AssignBuildingTemptation(&building->GetTemptation(), building);
            numBuildings++;
        }
    }
}