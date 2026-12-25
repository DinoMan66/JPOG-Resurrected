// ARoadIntersection: the buildings that stand at a road point.
#include "ARoadPoint.h"
#include "AUnitBuilding.h"

void ARoadIntersection::AddBuilding(AUnitBuilding* building)
{
    CheckForDestroyedBuildings();
    m_aBuildings[m_iNumBuildings++] = building->m_oProxy;
}

bool ARoadIntersection::RemoveBuilding(AUnitBuilding* building)
{
    CheckForDestroyedBuildings();
    for (int i = 0; i < m_iNumBuildings; i++)
    {
        if (building == AUnit::GetUnitFromProxy(m_aBuildings[i]))
        {
            return RemoveBuilding(i);
        }
    }
    return false;
}

void ARoadIntersection::RemoveAllBuildings()
{
    for (int i = 0; i < m_iNumBuildings; i++)
    {
        m_aBuildings[i] = 0;
    }
    m_iNumBuildings = 0;
}

AKinematicsObstructionArray* ARoadIntersection::GetKinematicsObstructionArrayFromBuildings()
{
    AKinematicsObstructionArray* array = 0;
    for (int i = 0; i < m_iNumBuildings; i++)
    {
        AUnitBuilding* building = static_cast<AUnitBuilding*>(AUnit::GetUnitFromProxy(m_aBuildings[i]));
        if (building)
        {
            array = building->GetKinematicsObstructionArray();
            if (array)
            {
                break;
            }
        }
    }
    return array;
}
