// AEnvironmentManager: the terrain score of a region, in steps of 64 squares.
#include "AEnvironmentManager.h"

void AEnvironmentManager::RecomputeTerrainScore(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom)
{
    for (unsigned int y = top; y < bottom; y += 0x40)
    {
        for (unsigned int x = left; x < right; x += 0x40)
        {
            RecomputeTerrainScore(x, y);
        }
    }
}
