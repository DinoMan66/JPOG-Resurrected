// AUnitRoadBuilding: a building that stands on a road.
#include "AUnitRoadBuilding.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitRoadBuilding)

void AUnitRoadBuilding::DenitialiseUnitSpecific()
{
}

AKinematicsObstructionArray* AUnitRoadBuilding::GetKinematicsObstructionArray()
{
    return m_pKinematicsObstructions;
}
