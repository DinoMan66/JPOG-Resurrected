// ASafariNetworkManager: finding the network of a gate.
#include "ASafariNetworkManager.h"
#include "AParkManager.h"
#include "ASafariNetwork.h"
#include "ASimJPTerrain.h"

bool ASafariNetworkManager::CanPlaceGate(unsigned int x, unsigned int z, Toshi::TVector2 direction)
{
    if (!AParkManager::GetTerrain()->IsFence(x, z))
    {
        return false;
    }
    if (IsOccupiedByMultipleNetworks(x, z) == true)
    {
        return false;
    }
    ASafariNetwork* network = GetNetworkFromPosition(x, z, false);
    if (!network)
    {
        return false;
    }
    return network->CanPlaceGate(x, z, direction);
}

ASafariNetwork* ASafariNetworkManager::FindGateOwner(const Toshi::TVector2& position)
{
    for (Toshi::TNodeList<ASafariGateReference>::Iterator it = m_oGates.Begin(); it != Toshi::TNodeList<ASafariGateReference>::Iterator(m_oGates.End()); ++it)
    {
        if (it->m_oPosition.IsEqual(position))
        {
            return it->m_pNetwork;
        }
    }
    return 0;
}
