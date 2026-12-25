// AEnvironmentManager: the manager of the park environment.
#include "AEnvironmentManager.h"
#include "AUnit.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AEnvironmentManager)

AUnitBuilding* AEnvironmentManager::GetBuildingAtPos(unsigned int x, unsigned int y)
{
    return 0;
}

bool AEnvironmentManager::Destroy()
{
    return true;
}

unsigned int AEnvironmentManager::GetCachePosFromTerrainPos(unsigned int x, unsigned int y)
{
    x >>= 6;
    y >>= 6;
    return (x & 7) + (y & 7) * 8;
}

void AEnvironmentManager::SetGlobalButterflyMag(float magnitude, float time)
{
    m_fButterflyStartMag = m_fButterflyMag;
    m_fButterflyTargetMag = magnitude;
    m_fButterflyBlendTime = time;
    m_fButterflyElapsed = 0.0f;
    m_bButterflyBlending = true;
}

float AEnvironmentManager::GetTerrainScore(unsigned int x, unsigned int z)
{
    return m_pTerrainScores[(z >> 6) * m_iScoreWidth + (x >> 6)].m_sScore * sm_fOOMaxTerScoreBlockMag;
}

void AEnvironmentManager::AddExcretement(AUnit* unit)
{
    AUnitProxyNode* node = new AUnitProxyNode;
    node->m_oProxy = unit->m_oProxy;
    m_oExcretement.InsertTail(node);
}

void AEnvironmentManager::RemoveExcretement(AUnit* unit)
{
    if (unit)
    {
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = m_oExcretement.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(m_oExcretement.End());)
        {
            Toshi::TNodeList<AUnitProxyNode>::Iterator next = it;
            ++next;
            AUnitProxyNode* node = it.Get();
            AUnit* other = node->GetUnit();
            if (!other || other->GetUID() == unit->GetUID())
            {
                m_oExcretement.Remove(node);
                delete node;
            }
            it = next;
        }
    }
}
