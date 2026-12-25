// ARoadIntersection: removing the buildings that are gone.
#include "ARoadPoint.h"
#include "AUnitBuilding.h"
#include "ARoadSegment.h"
#include "AVisitorTemptationRef.h"
#include "ABuildingExit.h"

void ARoadIntersection::CheckForDestroyedBuildings()
{
    for (int i = 0; i < m_iNumBuildings; i++)
    {
        if (AUnit::GetUnitFromProxy(m_aBuildings[i]) == 0)
        {
            RemoveBuilding(i);
        }
    }
}
