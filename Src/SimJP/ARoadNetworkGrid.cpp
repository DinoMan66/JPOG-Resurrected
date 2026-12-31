// ARoadNetwork: the grid of road points.
#include "ARoadNetwork.h"
#include "AParkManager.h"
#include "ARoadAddonType.h"
#include "ARoadPoint.h"
#include "ASaveData.h"
#include "ASimJPTerrain.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

bool ARoadNetwork::Create()
{
    m_iGridShift = 5;
    m_uiGridSize = AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX() >> 5;
    if (m_uiGridSize << 5 < AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX())
    {
        m_uiGridSize++;
    }
    m_pGrid = new Toshi::TNodeList<ARoadPoint>[m_uiGridSize * m_uiGridSize];
    m_pTerrain = AParkManager::GetTerrain();
    sm_pRoadUnitType = AUnitManager::GetUnitManager()->GetUnitType("road");
    return true;
}

void ARoadNetwork::DestroyRoads()
{
    m_iCurrentSquare = 0;
    m_pCurrentPoint = 0;
    for (unsigned int i = 0; i < m_uiGridSize * m_uiGridSize; i++)
    {
        while (m_pGrid[i].Count() > 0)
        {
            m_pGrid[i].Head()->Destroy();
        }
        m_pGrid[i].DeleteAll();
    }
    m_oLooseRoadPoints.DeleteAll();
    ARoadPoint::DestroyAllAddonModels();
}

bool ARoadNetwork::Serialise(ASaveData& data)
{
    // The roads are saved as plain roads; PreSerialise and Deserialise take care of the rest.
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int sizeX = terrain->GetHeightField()->GetFieldSizeX();
    unsigned int sizeZ = terrain->GetHeightField()->GetFieldSizeZ();
    for (unsigned int z = 0; z < sizeZ; z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (unsigned int x = 0; x < sizeX; x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            unsigned int flags = terrain->GetUIFlags(x, z);
            if (flags == ASimJPTerrain::s_uiDirtyRoad || flags == ASimJPTerrain::s_uiRoadWithBench || flags == ASimJPTerrain::s_uiDirtyRoadWithBench
                || flags == ASimJPTerrain::s_uiRoadWithBin || flags == ASimJPTerrain::s_uiDirtyRoadWithBin)
            {
                terrain->SetUIFlags(x, z, ASimJPTerrain::s_uiRoad);
            }
        }
    }
    return true;
}

void ARoadNetwork::PreSerialise()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    int binIndex = GetBinRoadAddonIndex();
    int benchIndex = GetBenchRoadAddonIndex();
    for (unsigned int i = 0; i < m_uiGridSize * m_uiGridSize; i++)
    {
        for (Toshi::TNodeList<ARoadPoint>::Iterator it = m_pGrid[i].Begin(); it != Toshi::TNodeList<ARoadPoint>::Iterator(m_pGrid[i].End()); ++it)
        {
            bool dirty = it->IsDirty();
            int addonIndex = it->GetAddonIndex();
            int x = it->GetPosition().m_sX;
            int z = it->GetPosition().m_sY;
            unsigned int oldFlags = terrain->GetUIFlags(x, z);
            unsigned int flags;
            if (addonIndex == binIndex)
            {
                flags = dirty ? ASimJPTerrain::s_uiDirtyRoadWithBin : ASimJPTerrain::s_uiRoadWithBin;
            }
            else if (addonIndex == benchIndex)
            {
                flags = dirty ? ASimJPTerrain::s_uiDirtyRoadWithBench : ASimJPTerrain::s_uiRoadWithBench;
            }
            else
            {
                flags = dirty ? ASimJPTerrain::s_uiDirtyRoad : ASimJPTerrain::s_uiRoad;
            }
            if (flags != oldFlags)
            {
                terrain->GetUIFlags(x, z);
                terrain->SetUIFlags(x, z, flags);
            }
        }
    }
}

int ARoadNetwork::GetRoadAddonTypeIndexForModel(Toshi::TCString model)
{
    int numAddonTypes = m_apAddonTypes.Count();
    for (int i = 0; i < numAddonTypes; i++)
    {
        if (m_apAddonTypes[i]->GetModelName()->CompareNoCase(model, -1) == 0)
        {
            return i;
        }
    }
    return -1;
}
