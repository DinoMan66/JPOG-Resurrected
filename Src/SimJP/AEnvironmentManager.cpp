// AEnvironmentManager: the manager of the park environment.
#include "AEnvironmentManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AEnvironmentManager)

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
    return ((x >> 6) & 7) + ((y >> 6) & 7) * 8;
}

void AEnvironmentManager::SetGlobalButterflyMag(float magnitude, float time)
{
    m_fButterflyStartMag = m_fButterflyMag;
    m_fButterflyTargetMag = magnitude;
    m_fButterflyBlendTime = time;
    m_fButterflyElapsed = 0.0f;
    m_bButterflyBlending = true;
}
