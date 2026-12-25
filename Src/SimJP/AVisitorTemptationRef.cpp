// AVisitorTemptationRef: where a visitor found something that tempts them.
#include "AVisitorTemptationRef.h"
#include <stddef.h>

// the road point is left as it was: nothing reads it without a road segment
AVisitorTemptationRef::AVisitorTemptationRef()
{
    m_pTemptation = 0;
    m_pBuilding = 0;
    m_pRoadSegment = 0;
    m_iDistance = 0;
}

int AVisitorTemptationRef::GetDistance() const
{
    return m_iDistance;
}

ARoadPoint* AVisitorTemptationRef::GetRoadPoint() const
{
    return m_pRoadPoint;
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
