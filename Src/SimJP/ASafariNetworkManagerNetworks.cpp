// ASafariNetworkManager: the networks and the gates they use.
#include "ASafariNetworkManager.h"
#include "AParkManager.h"
#include "ASafariNetwork.h"
#include "AVisSafariComponent.h"
#include "TNewDelete.h"

ASafariNetworkManager::ASafariNetworkManager()
{
}

ASafariNetwork* ASafariNetworkManager::CreateNetwork()
{
    ASafariNetworkNode* node = new ASafariNetworkNode;
    node->m_pNetwork = static_cast<ASafariNetwork*>(ASafariNetwork::m_sClass.CreateObject());
    m_oNetworks.InsertTail(node);
    return node->m_pNetwork;
}

void ASafariNetworkManager::RemoveNetwork(ASafariNetwork* network)
{
    for (Toshi::TNodeList<ASafariNetworkNode>::Iterator it = m_oNetworks.Begin(); it != Toshi::TNodeList<ASafariNetworkNode>::Iterator(m_oNetworks.End()); ++it)
    {
        if (it->m_pNetwork == network)
        {
            m_oNetworks.Remove(it.Get())->Delete();
            return;
        }
    }
    AParkManager::GetSafariNetworkManager()->RefreshTerrainFlags();
}

void ASafariNetworkManager::SwitchUserControlledState(AUnitComponent* component)
{
    for (Toshi::TNodeList<ASafariComponentNode>::Iterator it = m_oSafariComponents.Begin(); it != Toshi::TNodeList<ASafariComponentNode>::Iterator(m_oSafariComponents.End()); ++it)
    {
        if (it->m_pComponent != component)
        {
            static_cast<AVisSafariComponent*>(it->m_pComponent)->SwitchOffUserControlledState();
        }
    }
}

Toshi::TManagedPtr<AUnitProxy> ASafariNetworkManager::GetFirstAvailableSafariJeep()
{
    return static_cast<AVisSafariComponent*>(m_oSafariComponents.Head()->m_pComponent)->GetSafariJeep();
}

void ASafariNetworkManager::RemoveRoadDecal(unsigned int x, unsigned int y)
{
    for (Toshi::TNodeList<ASafariNetworkNode>::Iterator it = m_oNetworks.Begin(); it != m_oNetworks.End(); ++it)
    {
        if (it->m_pNetwork)
        {
            it->m_pNetwork->RemoveRoadDecal(x, y);
        }
    }
}

void ASafariNetworkManager::ReferenceGate(const Toshi::TVector2& position, ASafariNetwork* network)
{
    ASafariGateReference* gate = new ASafariGateReference;
    gate->m_pNetwork = network;
    gate->m_oPosition = position;
    m_oGates.InsertTail(gate);
}

ASafariNetworkManager::~ASafariNetworkManager()
{
}
