// AVisitorBehaviour: the behaviour of a visitor.
#include "AVisitorBehaviour.h"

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
