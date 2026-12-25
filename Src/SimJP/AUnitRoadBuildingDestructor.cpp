// AUnitRoadBuilding: the destructor.
#include "AUnitRoadBuilding.h"
#include "AKinematicsObstructionArray.h"
#include "TNewDelete.h"

AUnitRoadBuilding::~AUnitRoadBuilding()
{
    delete m_pKinematicsObstructions;
}
