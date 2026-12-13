// AVisitorTemptationRef: where a visitor found something that tempts them.
#include "AVisitorTemptationRef.h"
#include <stddef.h>

int AVisitorTemptationRef::GetDistance() const
{
    return m_iDistance;
}

ARoadPoint* AVisitorTemptationRef::GetRoadPoint() const
{
    return m_pRoadPoint;
}

ARoadSegment* AVisitorTemptationRef::GetRoadSegment() const
{
    return m_pRoadSegment;
}

AUnitBuilding* AVisitorTemptationRef::GetBuilding() const
{
    return m_pBuilding;
}

const AVisitorTemptation* AVisitorTemptationRef::GetTemptation() const
{
    return m_pTemptation;
}

bool AVisitorTemptationRef::IsNullTemptation() const
{
    return m_pTemptation == 0;
}

void AVisitorTemptationRef::AssignBuildingTemptation(const AVisitorTemptation* temptation, AUnitBuilding* building)
{
    m_pTemptation = temptation;
    m_pBuilding = building;
    m_pRoadSegment = NULL;
    m_pRoadPoint = NULL;
    m_iDistance = 1;
}

void AVisitorTemptationRef::AssignRoadTemptation(const AVisitorTemptation* temptation, ARoadSegment* segment, ARoadPoint* point, int distance)
{
    m_pTemptation = temptation;
    m_pBuilding = NULL;
    m_pRoadSegment = segment;
    m_pRoadPoint = point;
    m_iDistance = distance;
}
