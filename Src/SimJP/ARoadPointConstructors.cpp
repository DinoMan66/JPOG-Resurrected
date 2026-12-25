// ARoadPoint: construction.
#include "ARoadPoint.h"
#include "AUnitFactoryUnitType.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ASafariNetworkManager.h"
#include "ASimJPTerrain.h"
#include "ATreeManager.h"

ARoadPoint::ARoadPoint()
    : m_pIntersection(0), m_pAddon(0), m_ucFlags(0), m_ucConnections(0)
{
    m_oPosition.m_sX = 0;
    m_oPosition.m_sY = 0;
    ARoadNetwork::GetUnitTypeForRoad()->m_uiNumUnits++;
    m_unk28 = 0;
    m_pSelectionDecal = 0;
    m_unk30 = 0;
    m_unk34 = 0;
    m_unk38 = 0;
    m_unk3C = 0;
    m_unk40 = 0;
    m_unk44 = 0;
}

ARoadPoint::ARoadPoint(int x, int y)
    : m_pIntersection(0), m_pAddon(0), m_ucFlags(0), m_ucConnections(0)
{
    m_oPosition.m_sX = x;
    m_oPosition.m_sY = y;
    ARoadNetwork::GetUnitTypeForRoad()->m_uiNumUnits++;
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    terrain->IsTree(x, y);
    AParkManager::GetSafariNetworkManager()->RemoveRoadDecal(x, y);
    terrain->SetUIFlags(x, y, ASimJPTerrain::s_uiRoad);
    AParkManager::GetTreeManager()->ResetCacheRegion(x - 12, y - 12, x + 12, y + 12, true);
    m_unk28 = 0;
    m_pSelectionDecal = 0;
    m_unk30 = 0;
    m_unk34 = 0;
    m_unk38 = 0;
    m_unk3C = 0;
    m_unk40 = 0;
    m_unk44 = 0;
}
