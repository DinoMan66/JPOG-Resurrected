// AEnvironmentManager::Create: the scores of the terrain, one for each block of 64 x 64.
#include "AEnvironmentManager.h"
#include "AParkManager.h"
#include "AUnit.h"
#include "AUnitManager.h"
#include "ASimJPTerrain.h"
#include "TNewDelete.h"

bool AEnvironmentManager::Create()
{
    m_unk04 = new AParticles*[64];
    m_unk08 = new AParticles*[64];
    unsigned int i;
    for (i = 0; i < 64; i++)
    {
        m_unk04[i] = 0;
        m_unk08[i] = 0;
    }
    m_iScoreWidth = (AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX() - 1) / 64 + 1;
    m_unk28 = (AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ() - 1) / 64 + 1;
    m_pTerrainScores = new TerrainScore[m_iScoreWidth * m_unk28];
    for (unsigned int z = 0; z < AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ(); z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (unsigned int x = 0; x < AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX(); x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            m_pTerrainScores[(x >> 6) + m_iScoreWidth * (z >> 6)].m_sScore = 0;
        }
    }
    RecomputeTerrainScore(0, 0, AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX(), AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ());
    for (i = 0; i < m_iScoreWidth * m_unk28; i++)
    {
        if (!m_pTerrainScores[i].f5c7690())
        {
            m_pTerrainScores[i].f5c7420(true, true);
        }
    }
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying())
        {
            it->AddToTerrainScore();
        }
    }
    return true;
}
