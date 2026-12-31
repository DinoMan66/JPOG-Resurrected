// ASimJPTerrain: where a line meets the terrain.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"

// Steps along the line; below the terrain it goes back and halves the step. -1 when the line stays above the terrain.
float ASimJPTerrain::CalcTerrainIntersectDist(const Toshi::TVector3& origin, const Toshi::TVector3& direction, float maxDistance) const
{
    float step = 10.0f;
    float distance = 0.0f;
    while (distance < maxDistance && step >= 1.0f)
    {
        Toshi::TVector3 position = origin + direction * distance;
        if (-position.y < GetHeight((int)position.x, (int)position.z))
        {
            distance -= step;
            step *= 0.5f;
        }
        distance += step;
    }
    if (distance < maxDistance)
    {
        return distance;
    }
    return -1.0f;
}
