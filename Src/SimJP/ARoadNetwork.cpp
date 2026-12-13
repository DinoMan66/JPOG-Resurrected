// ARoadNetwork: the roads of the park.
#include "ARoadNetwork.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadNetwork)

void ARoadNetwork::StepRecompute()
{
}

void ARoadNetwork::Recompute()
{
}

ARoadAddonType* ARoadNetwork::GetRoadAddonType(int index)
{
    return m_apAddonTypes[index];
}

AUnitFactoryUnitType* ARoadNetwork::GetUnitTypeForRoad()
{
    return g_850830;
}

ARoadNetwork* ARoadNetwork::GetRoadNetwork()
{
    return g_850058;
}

void ARoadNetwork::BuildBaseZone()
{
}

void ARoadNetwork::AddObstacle(AZone& zone)
{
}

void ARoadNetwork::AddObstacle(Toshi::TVector2* points, int count, bool closed)
{
}
