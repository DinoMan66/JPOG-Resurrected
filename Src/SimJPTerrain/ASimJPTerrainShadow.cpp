// ASimJPTerrain::GetShadow - the light on one height sample, from the slopes to its neighbours.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"
#include "ASimJPHeightField.h"

// The slopes to the neighbours on both sides along x (the sample itself stands in at the edges) and across
// the sample along z; the normal is the sum of the normals of the triangles on both sides of the sample,
// (1, right, 0) x (0, slopeZ, 2) and (1, -left, 0) x (0, slopeZ, 2), and the light is its angle to the sun.
float ASimJPTerrain::GetShadow(unsigned int x, unsigned int z) const
{
    float height = GetHeight(x, z);
    float left;
    float right;
    if (x == 0)
    {
        left = height - GetHeight(x, z);
        right = height - GetHeight(x + 1, z);
    }
    else
    {
        left = height - GetHeight(x - 1, z);
        if (x >= GetSizeX() - 1)
        {
            right = height - GetHeight(x, z);
        }
        else
        {
            right = height - GetHeight(x + 1, z);
        }
    }
    float slopeZ;
    if (z > 0)
    {
        if (z >= GetSizeZ() - 1)
        {
            float ahead = GetHeight(x, z);
            slopeZ = GetHeight(x, z - 1) - ahead;
        }
        else
        {
            float ahead = GetHeight(x, z + 1);
            slopeZ = GetHeight(x, z - 1) - ahead;
        }
    }
    else
    {
        float ahead = GetHeight(x, z + 1);
        slopeZ = GetHeight(x, z) - ahead;
    }
    Toshi::TVector3 normal;
    normal.x = (right * 2.0f - 0.0f * slopeZ) + (-left * 2.0f - 0.0f * slopeZ);
    normal.y = (0.0f * 0.0f - 1.0f * 2.0f) + (0.0f * 0.0f - 1.0f * 2.0f);
    normal.z = (1.0f * slopeZ - right * 0.0f) + (1.0f * slopeZ - -left * 0.0f);
    normal.Normalise();
    float light = Toshi::TVector3::DotProduct(normal, s_vSunlight);
    if (light < 0.0f)
    {
        light = 0.0f;
    }
    return light;
}
