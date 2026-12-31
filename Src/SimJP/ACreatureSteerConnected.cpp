// ACreatureSteer: Bresenham's line over the passability map.
#include "ACreatureSteer.h"
#include "ASteerManager.h"

// Is every square on the way free, and the way round every corner?
bool ACreatureSteer::BresCheckConnected(int fromX, int fromZ, int toX, int toZ)
{
    int stepZ = ASteerManager::GetSteerManager()->m_iPassabilityWidth;
    int cell = stepZ * fromZ + fromX;
    int distanceX = toX - fromX;
    int distanceZ = toZ - fromZ;
    int stepX;
    if (distanceX < 0)
    {
        distanceX = -distanceX;
        stepX = -1;
    }
    else
    {
        stepX = 1;
    }
    if (distanceZ < 0)
    {
        distanceZ = -distanceZ;
        stepZ = -stepZ;
    }
    int error = 0;
    bool moved = false;
    unsigned int i;
    if (distanceX > distanceZ)
    {
        for (i = 0; i < distanceX; i++)
        {
            error += distanceZ;
            if (error > distanceX)
            {
                error -= distanceX;
                moved = true;
                cell += stepZ;
            }
            cell += stepX;
            if (ASteerManager::GetSteerManager()->GetBytePassabilityRaw(cell, m_uiLevel) >= 0xFD)
            {
                return false;
            }
            if (moved && ASteerManager::GetSteerManager()->GetBytePassabilityRaw(cell - stepX, m_uiLevel) >= 0xFD
                && ASteerManager::GetSteerManager()->GetBytePassabilityRaw(cell - stepZ, m_uiLevel) >= 0xFD)
            {
                return false;
            }
        }
    }
    else
    {
        for (i = 0; i < distanceZ; i++)
        {
            error += distanceX;
            if (error > distanceZ)
            {
                error -= distanceZ;
                moved = true;
                cell += stepX;
            }
            cell += stepZ;
            if (ASteerManager::GetSteerManager()->GetBytePassabilityRaw(cell, m_uiLevel) >= 0xFD)
            {
                return false;
            }
            if (moved && ASteerManager::GetSteerManager()->GetBytePassabilityRaw(cell - stepX, m_uiLevel) >= 0xFD
                && ASteerManager::GetSteerManager()->GetBytePassabilityRaw(cell - stepZ, m_uiLevel) >= 0xFD)
            {
                return false;
            }
        }
    }
    return true;
}
