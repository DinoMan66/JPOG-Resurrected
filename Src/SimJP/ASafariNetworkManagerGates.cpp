// ASafariNetworkManager: removing gates and redrawing.
#include "ASafariNetworkManager.h"
#include "ASafariNetwork.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "AUnitBuilding.h"
#include "ARegisteredClasses.h"

void ASafariNetworkManager::RefreshTerrainFlags()
{
    for (Toshi::TNodeList<ASafariNetworkNode>::Iterator it = m_oNetworks.Begin(); it != m_oNetworks.End(); ++it)
    {
        if (it->m_pNetwork)
        {
            it->m_pNetwork->RefreshTerrainFlags();
        }
    }
}

void ASafariNetworkManager::RemoveOwnersReferencedGates(ASafariNetwork* network)
{
    Toshi::TNodeList<ASafariGateReference>::Iterator it = m_oGates.Begin();
    while (it != Toshi::TNodeList<ASafariGateReference>::Iterator(m_oGates.End()))
    {
        if (it->m_pNetwork == network)
        {
            ASafariGateReference* gate = it.Get();
            ++it;
            delete m_oGates.Remove(gate);
        }
        else
        {
            ++it;
        }
    }
}

void ASafariNetworkManager::RemoveReferencedGate(const Toshi::TVector2& position, ASafariNetwork* network)
{
    for (Toshi::TNodeList<ASafariGateReference>::Iterator it = m_oGates.Begin(); it != Toshi::TNodeList<ASafariGateReference>::Iterator(m_oGates.End()); ++it)
    {
        if (it->m_oPosition.IsEqual(position))
        {
            delete m_oGates.Remove(it.Get());
            return;
        }
    }
}

ASafariNetworkNode::~ASafariNetworkNode()
{
    if (m_pNetwork)
    {
        m_pNetwork->Delete();
    }
}

void ASafariNetworkNode::Delete()
{
    delete this;
}

Toshi::TVector2 ASafariNetworkManager::PlaceGate(unsigned int x, unsigned int z)
{
    AWallManager* wallManager = AParkManager::GetWallManager();
    AWallUnitNode* wall = wallManager->GetWall(x, z, static_cast<eWallDirEnum>(0), true);
    if (!wallManager->GetAddonAtPos(x, z))
    {
        wall = wallManager->ChangeWallIntoAddon(wall, AWallManager::WALLADDON_GATE, false, 0);
        AParkManager::GetBuildingAnimSys()->AddBuilding(wall->GetAddonUnit(), static_cast<ABuildingAnimationSystem::BUILDINGANIM>(0));
    }
    AUnitBuilding* gate = wall->GetAddonUnit();
    Toshi::TVector2 position(wall->GetPosition().x, wall->GetPosition().z);
    ASafariNetwork* network = GetNetworkFromPosition(x, z, true);
    network->ModifyNetworkToFitGate(Toshi::TVector2(static_cast<float>(x), static_cast<float>(z)), position, static_cast<AUnit*>(gate));
    ReferenceGate(position, network);
    return position;
}
