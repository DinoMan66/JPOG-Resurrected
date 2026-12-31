// ASimJPTerrain: is the ground around a building site even enough?  In a file of its own: it calls the other tests out of line.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"
#include "ASimJPHeightField.h"
#include "TMath.h"
#include "TVector.h"
#include <math.h>

// The heights along the border of the region may differ by 2 at most
bool ASimJPTerrain::IsSafeToPlaceStructure(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const
{
    unsigned int temp;

    if (x0 > x1)
    {
        temp = x0;
        x0 = x1;
        x1 = temp;
    }
    if (z0 > z1)
    {
        temp = z0;
        z0 = z1;
        z1 = temp;
    }
    if (IsBuildingInRegion(x0, z0, x1, z1) == true)
    {
        return false;
    }

    bool building = false;
    float highestBuilding = -1000000.0f;
    float lowestBuilding = 1000000.0f;
    float highest = -1000000.0f;
    float lowest = 1000000.0f;
    for (unsigned int z = z0 - 1; z < z1 + 1; z += 8)
    {
        for (unsigned int x = x0 - 1; x < x1 + 1; x += 8)
        {
            float height = GetHeight(x, z);
            unsigned int flags = GetUIFlags(x, z);
            if (IsBuildingOrFenceFlag(flags))
            {
                building = true;
                if (height < lowestBuilding)
                {
                    lowestBuilding = height;
                }
                if (height > highestBuilding)
                {
                    highestBuilding = height;
                }
            }
            if (height < lowest)
            {
                lowest = height;
            }
            if (height > highest)
            {
                highest = height;
            }
            // only the border
            if (z != z0 - 1 || z == z1)
            {
                x = x1 - 1;
            }
        }
    }
    if (highest - lowest > 2.0f)
    {
        return false;
    }
    if (building == true && highestBuilding - lowestBuilding > 2.0f)
    {
        return false;
    }
    return true;
}

// How rough the ground of the region is, from 0 to 1: twice the mean height step between neighbouring samples,
// plus twice the mean number of tree corners (a quarter each) of its sections; half of the sum, at most 1.
float ASimJPTerrain::GetTerrainScore(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const
{
    float roughness = 0.0f;
    unsigned int x;
    unsigned int z;
    for (z = z0; z < z1; z++)
    {
        for (x = x0; x < x1; x++)
        {
            roughness += fabs(GetHeight(x, z) - GetHeight(x + 1, z));
            roughness += fabs(GetHeight(x, z) - GetHeight(x, z + 1));
        }
    }
    float slope = roughness / (float)((z1 - z0) * (x1 - x0)) * 2.0f;
    unsigned int sectionX0 = x0 >> 4;
    unsigned int sectionZ0 = z0 >> 4;
    unsigned int sectionX1 = x1 >> 4;
    unsigned int sectionZ1 = z1 >> 4;
    float trees = 0.0f;
    for (z = sectionZ0; z < sectionZ1; z++)
    {
        for (x = sectionX0; x < sectionX1; x++)
        {
            unsigned int flags = GetSectionFlags(x, z);
            if (IsUIFlagATree((flags >> s_uiTLUIShift) & 0x1F))
            {
                trees += 0.25f;
            }
            if (IsUIFlagATree((flags >> s_uiTRUIShift) & 0x1F))
            {
                trees += 0.25f;
            }
            if (IsUIFlagATree((flags >> s_uiBLUIShift) & 0x1F))
            {
                trees += 0.25f;
            }
            if (IsUIFlagATree((flags >> s_uiBRUIShift) & 0x1F))
            {
                trees += 0.25f;
            }
        }
    }
    trees = 1.0f / (float)((sectionZ1 - sectionZ0) * (sectionX1 - sectionX0)) * trees;
    float score = (slope + trees * 2.0f) * 0.5f;
    return Toshi::TMath::Min(1.0f, score);
}

// Can the ground under an elliptic site (radii radiusX and radiusZ around centre) be levelled to height with
// the given slope at its edge, without moving the ground under a building or a fence?  Looks at the four
// corners of the 8 x 8 block that holds (x, z): a corner inside the site, or one whose levelled height would
// lie between its own height and the site's, must not hold a building or a fence.
bool ASimJPTerrain::IsSafeToLevelCircleRegionUI(unsigned int x, unsigned int z, const Toshi::TVector2& centre,
                                                float radiusX, float radiusZ, float height, float slope) const
{
    unsigned int x0 = x & ~7;
    unsigned int z0 = z & ~7;
    unsigned int x1 = x0 + 7;
    unsigned int z1 = z0 + 7;
    float radiusZSq = radiusZ * radiusZ;
    float innerSq = Toshi::TMath::Min(radiusX * radiusX, radiusZSq);
    float range = (ASimJPHeightField::sm_fMaxHeight - ASimJPHeightField::sm_fMinHeight) * slope;
    float outer = range + Toshi::TMath::Max(radiusX, radiusZ);
    float fallPerUnit = -(1.0f / slope);
    float risePerUnit = 1.0f / slope;
    float outerSq = outer * outer;
    float axisRatio = radiusZ / radiusX;
    float axisRatioSq = axisRatio * axisRatio;
    unsigned int cornerZ = 0;
    unsigned int cornerX = 0;
    for (int corner = 0; corner < 4; corner++)
    {
        switch (corner)
        {
        case 0:
            cornerX = x0;
            cornerZ = z0;
            break;
        case 1:
            cornerX = x0;
            cornerZ = z1;
            break;
        case 2:
            cornerX = x1;
            cornerZ = z0;
            break;
        case 3:
            cornerX = x1;
            cornerZ = z1;
            break;
        }
        Toshi::TVector2 offset((float)(int)cornerX, (float)(int)cornerZ);
        offset.Subtract(centre);
        float distanceSq = offset.MagnitudeSq();
        if (distanceSq < innerSq)
        {
            if (IsBuildingOrFenceFlag(GetUIFlags(cornerX, cornerZ)))
            {
                return false;
            }
            continue;
        }
        // the squared distance from the centre to the edge of the ellipse in the corner's direction
        offset.Multiply(offset);
        float edgeSq = ((offset.x + offset.y) * radiusZSq) / (offset.y * axisRatioSq + offset.x);
        if (distanceSq <= edgeSq)
        {
            if (IsBuildingOrFenceFlag(GetUIFlags(cornerX, cornerZ)))
            {
                return false;
            }
        }
        else if (distanceSq <= outerSq)
        {
            float beyond = sqrt(distanceSq) - sqrt(edgeSq);
            if (beyond <= range)
            {
                float ground = GetHeight(cornerX, cornerZ);
                float fraction;
                if (height > ground)
                {
                    fraction = (beyond * fallPerUnit + height - ground) / fabs(height - ground);
                }
                else
                {
                    fraction = (ground - (beyond * risePerUnit + height)) / fabs(height - ground);
                }
                if (fraction > 0.0f)
                {
                    float levelled = fraction * (height - ground) + ground;
                    if (((levelled > ground && levelled <= height) || (levelled < ground && levelled >= height)) &&
                        IsBuildingOrFenceFlag(GetUIFlags(cornerX, cornerZ)))
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

// The same test for a rectangular site of sizeX by sizeZ around centre.  A point inside the site's 8 x 8 blocks
// only needs to be free of buildings and fences; otherwise the four corners of its block are tested against
// the distance from the site's rectangle.
bool ASimJPTerrain::IsSafeToLevelSquareRegionUI(unsigned int x, unsigned int z, const Toshi::TVector2& centre,
                                                unsigned int sizeX, unsigned int sizeZ, float height, float slope) const
{
    int centreX = (int)centre.x;
    int halfX = sizeX >> 1;
    int centreZ = (int)centre.y;
    int halfZ = sizeZ >> 1;
    if (((centreX - halfX) & ~7) <= x && x <= ((centreX + halfX) & ~7) &&
        ((centreZ - halfZ) & ~7) <= z && z <= ((centreZ + halfZ) & ~7))
    {
        return !IsBuildingOrFenceFlag(GetUIFlags(x, z));
    }
    unsigned int x0 = x & ~7;
    unsigned int z0 = z & ~7;
    unsigned int x1 = x0 + 7;
    unsigned int z1 = z0 + 7;
    float maxChange = Toshi::TMath::Max(ASimJPHeightField::sm_fMaxHeight - height, height - ASimJPHeightField::sm_fMinHeight);
    float reachSq = maxChange * slope * maxChange * slope;
    float fallPerUnit = -(1.0f / slope);
    float risePerUnit = 1.0f / slope;
    unsigned int cornerZ = 0;
    unsigned int cornerX = 0;
    for (int corner = 0; corner < 4; corner++)
    {
        switch (corner)
        {
        case 0:
            cornerX = x0;
            cornerZ = z0;
            break;
        case 1:
            cornerX = x0;
            cornerZ = z1;
            break;
        case 2:
            cornerX = x1;
            cornerZ = z0;
            break;
        case 3:
            cornerX = x1;
            cornerZ = z1;
            break;
        }
        Toshi::TVector2 offset((float)(int)cornerX, (float)(int)cornerZ);
        offset.Subtract(centre);
        offset.Abs();
        if (offset.x < halfX && offset.y < halfZ && IsBuildingOrFenceFlag(GetUIFlags(cornerX, cornerZ)))
        {
            return false;
        }
        // the offset from the nearest point of the site's rectangle
        if (offset.x > halfX)
        {
            offset.x -= halfX;
        }
        else
        {
            offset.x = 0.0f;
        }
        if (offset.y > halfZ)
        {
            offset.y -= halfZ;
        }
        else
        {
            offset.y = 0.0f;
        }
        float distanceSq = offset.MagnitudeSq();
        if (distanceSq <= reachSq)
        {
            float ground = GetHeight(cornerX, cornerZ);
            float difference = height - ground;
            float limit = slope * fabs(difference);
            if (distanceSq <= limit * limit)
            {
                float distance = sqrt(distanceSq);
                float fraction;
                if (ground < height)
                {
                    fraction = (distance * fallPerUnit + height - ground) / fabs(difference);
                }
                else
                {
                    fraction = (ground - (distance * risePerUnit + height)) / fabs(difference);
                }
                if (fraction > 0.0f)
                {
                    float levelled = fraction * difference + ground;
                    if (((levelled >= ground && levelled <= height) || (levelled <= ground && levelled >= height)) &&
                        IsBuildingOrFenceFlag(GetUIFlags(cornerX, cornerZ)))
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

// Can the ground under a rectangle around centre be levelled to height, with slopes of the given ratio around it, without moving the ground
// under a building or a fence?  Looks at the rectangle first, then outwards from its four sides for as long as the slope is still off the
// old ground, and last at the four corners, as far out as the sides had to go.
bool ASimJPTerrain::IsSafeToLevelSquareRegion(const Toshi::TVector2& centre, unsigned int sizeX, unsigned int sizeZ, float height,
                                              float slope) const
{
    if (height < -1.0f || height >= 50.0f)
    {
        return false;
    }

    unsigned int x0 = ((unsigned int)centre.x - (sizeX >> 1)) & ~7;
    unsigned int x1 = ((unsigned int)centre.x + (sizeX >> 1)) & ~7;
    unsigned int z0 = ((unsigned int)centre.y - (sizeZ >> 1)) & ~7;
    unsigned int z1 = ((unsigned int)centre.y + (sizeZ >> 1)) & ~7;
    unsigned int farthestX0 = x0;
    unsigned int farthestX1 = x1;
    unsigned int farthestZ0 = z0;
    unsigned int farthestZ1 = z1;
    unsigned int x;
    unsigned int z;
    for (z = z0; z <= z1; z += 8)
    {
        for (x = x0; x <= x1; x += 8)
        {
            if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
            {
                return false;
            }
        }
    }

    float rise = 1.0f / slope;

    // The four sides
    for (x = x0; x <= x1; x += 8)
    {
        bool below = height > GetHeight(x, z1);
        bool searching = true;
        z = z1 + 8;
        while (searching == true)
        {
            float ground = GetHeight(x, z);
            if (below == true ? ground <= (float)(z - z1) * -rise + height : ground >= (float)(z - z1) * rise + height)
            {
                if (z > farthestZ1)
                {
                    farthestZ1 = z;
                }
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
            z += 8;
        }
    }

    for (x = x0; x <= x1; x += 8)
    {
        bool below = height > GetHeight(x, z0);
        bool searching = true;
        z = z0 - 8;
        while (searching == true)
        {
            float ground = GetHeight(x, z);
            if (below == true ? ground <= (float)(z0 - z) * -rise + height : ground >= (float)(z0 - z) * rise + height)
            {
                if (z < farthestZ0)
                {
                    farthestZ0 = z;
                }
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
            z -= 8;
        }
    }

    for (z = z0; z <= z1; z += 8)
    {
        bool below = height > GetHeight(x0, z);
        bool searching = true;
        x = x0 - 8;
        while (searching == true)
        {
            float ground = GetHeight(x, z);
            if (below == true ? ground <= (float)(x0 - x) * -rise + height : ground >= (float)(x0 - x) * rise + height)
            {
                if (x < farthestX0)
                {
                    farthestX0 = x;
                }
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
            x -= 8;
        }
    }

    for (z = z0; z <= z1; z += 8)
    {
        bool below = height > GetHeight(x1, z);
        bool searching = true;
        x = x1 + 8;
        while (searching == true)
        {
            float ground = GetHeight(x, z);
            if (below == true ? ground <= (float)(x - x1) * -rise + height : ground >= (float)(x - x1) * rise + height)
            {
                if (x > farthestX1)
                {
                    farthestX1 = x;
                }
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
            x += 8;
        }
    }

    // The four corners
    Toshi::TVector2 offset;
    bool below;
    below = height > GetHeight(x0 - 8, z1 + 8);
    for (z = z1 + 8; z <= farthestZ1; z += 8)
    {
        bool searching = true;
        for (x = x0 - 8; x >= farthestX0 && searching == true; x -= 8)
        {
            float ground = GetHeight(x, z);
            offset.Set((float)(x0 - x), (float)(z - z1));
            if (below == true ? offset.Magnitude() * -rise + height >= ground : offset.Magnitude() * rise + height <= ground)
            {
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
        }
    }

    below = height > GetHeight(x1 + 8, z1 + 8);
    for (z = z1 + 8; z <= farthestZ1; z += 8)
    {
        bool searching = true;
        for (x = x1 + 8; x <= farthestX1 && searching == true; x += 8)
        {
            float ground = GetHeight(x, z);
            offset.Set((float)(x - x1), (float)(z - z1));
            if (below == true ? offset.Magnitude() * -rise + height >= ground : offset.Magnitude() * rise + height <= ground)
            {
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
        }
    }

    below = height > GetHeight(x0 - 8, z0 - 8);
    for (z = z0 - 8; z >= farthestZ0; z -= 8)
    {
        bool searching = true;
        for (x = x0 - 8; x >= farthestX0 && searching == true; x -= 8)
        {
            float ground = GetHeight(x, z);
            offset.Set((float)(x0 - x), (float)(z0 - z));
            if (below == true ? offset.Magnitude() * -rise + height >= ground : offset.Magnitude() * rise + height <= ground)
            {
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
        }
    }

    below = height > GetHeight(x1 + 8, z0 - 8);
    for (z = z0 - 8; z >= farthestZ0; z -= 8)
    {
        bool searching = true;
        for (x = x1 + 8; x <= farthestX1 && searching == true; x += 8)
        {
            float ground = GetHeight(x, z);
            offset.Set((float)(x - x1), (float)(z0 - z));
            if (below == true ? offset.Magnitude() * -rise + height >= ground : offset.Magnitude() * rise + height <= ground)
            {
                if (IsBuildingOrFenceFlag(GetUIFlags(x, z)) == true)
                {
                    return false;
                }
            }
            else
            {
                searching = false;
            }
        }
    }
    return true;
}
