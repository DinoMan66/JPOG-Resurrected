// AEnvironmentManager: the manager of the park environment.
#include "AEnvironmentManager.h"
#include "AGameController.h"
#include "AParticleSystem.h"
#include "AUnit.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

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

AEnvironmentManager::AEnvironmentManager()
    : m_unk04(0), m_unk08(0), m_pTerrainScores(0)
{
    m_unk28 = 0;
    m_iScoreWidth = 0;
    m_fButterflyMag = 1.0f;
    m_fButterflyStartMag = 0.0f;
    m_fButterflyTargetMag = 0.0f;
    m_fButterflyBlendTime = 0.0f;
    m_fButterflyElapsed = 0.0f;
    m_bButterflyBlending = false;
    m_unk30 = g_oTheApp.GetRootTask()->GetRandom().GetFloat() * 30.0f + 30.0f;
}

AEnvironmentManager::~AEnvironmentManager()
{
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    for (unsigned int i = 0; i < 0x40; i++)
    {
        particleSystem->StopParticles(m_unk04[i]);
        particleSystem->StopParticles(m_unk08[i]);
    }
    delete[] m_unk04;
    delete[] m_unk08;
    if (m_pTerrainScores)
    {
        delete[] m_pTerrainScores;
    }
}
