// AInteriorPath::AUserData: where a user of the path is, after loading.
#include "AInteriorPath.h"
#include "AUnitBuilding.h"

void AInteriorPath::AUserData::PostDeserialiseLink(AUnitBuilding& building)
{
    if (m_cNetworkIndex != -1)
    {
        m_pCurrentPath = building.GetInteriorNetworkForIndex(m_cNetworkIndex).m_ppPaths[m_cPathIndex];
    }
}
