// ARoadIntersection: removing one building.
#include "ARoadPoint.h"
#include "AUnitBuilding.h"

bool ARoadIntersection::RemoveBuilding(int index)
{
    m_aBuildings[index] = 0;
    if (index < m_iNumBuildings - 1)
    {
        m_aBuildings[index] = m_aBuildings[m_iNumBuildings - 1];
        m_aBuildings[m_iNumBuildings - 1] = 0;
    }
    m_iNumBuildings--;
    return true;
}
