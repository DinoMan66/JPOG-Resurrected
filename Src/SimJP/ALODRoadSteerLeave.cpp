// ALODRoadSteer: leaving the road.
#include "ALODRoadSteer.h"
#include "ARoadSegment.h"
#include "TNewDelete.h"

bool ALODRoadSteer::Imp_Command_DisconnectFromRoadNetwork()
{
    bool disconnected = false;
    if (m_pRoadSegment != 0)
    {
        disconnected = true;
        DecrementSegmentPopulation(m_pRoadSegment);
        m_pRoadSegment = 0;
    }
    if (m_pRoadPoint != 0)
    {
        disconnected = true;
        m_pRoadPoint = 0;
    }
    return disconnected;
}
