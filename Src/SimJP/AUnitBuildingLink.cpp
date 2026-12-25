// AUnitBuilding: the building that this one is linked to.
#include "AUnitBuilding.h"

void AUnitBuilding::LinkBuilding(AUnitBuilding& building)
{
    m_oLinkedBuilding = building.m_oProxy;
}
