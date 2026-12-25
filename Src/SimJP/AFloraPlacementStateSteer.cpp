// AFloraPlacementState: the paths around a new plant.
#include "AFloraPlacementState.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ASteerManager.h"

void AFloraPlacementState::RefreshSteerManager(unsigned int x, unsigned int z)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int maxX = x + 8;
    unsigned int maxZ = z + 8;
    int minX = x - 8;
    int minZ = z - 8;
    // whole blocks of eight squares
    minX -= minX & 7;
    minZ -= minZ & 7;
    maxX -= maxX & 7;
    maxZ -= maxZ & 7;
    maxX += 8;
    maxZ += 8;
    if (minX < 0)
    {
        minX = 0;
    }
    if (minZ < 0)
    {
        minZ = 0;
    }
    if (maxX >= terrain->GetSizeX())
    {
        maxX = terrain->GetSizeX() - 1;
    }
    if (maxZ >= terrain->GetSizeZ())
    {
        maxZ = terrain->GetSizeZ() - 1;
    }
    ASteerManager::GetSteerManager()->UpdatePathfinding(minX, minZ, maxX, maxZ, false);
}