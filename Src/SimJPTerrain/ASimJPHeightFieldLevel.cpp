// ASimJPHeightField: levelling a building site, and the mountains, hills and lakes that the player makes.  In a file of its own:
// it calls the other functions out of line.
#define SIMJPTERRAIN_EXPORTS
#define ASIMJPHEIGHTFIELDGENERATION_ACCESSORS_NOT_INLINED
#define ASIMJPHEIGHTFIELDGENERATION_SWAPBUFFERS_NOT_INLINED
#include <math.h>
#include "ASimJPHeightField.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPTerrain.h"
#include "TMath.h"

const float ASimJPHeightField::sm_fMaxHeight = 30.0f;
const float ASimJPHeightField::sm_fMinHeight = -7.0f;

// names: guess
static float s_fShoreBlend = 0.08f;             // the part of the blend in which the shore goes down into the water
static float s_fLakeHeight = -1.0f;             // the ground of a lake
static float s_fLakeNoise = 0.75f;              // how much of a lake's depth is noise
static float s_fLowestWaterEdge = -12.0f;

// Makes the ground in the ellipse around centre as high as "height". Around it the ground rises or falls with the given ratio until
// it meets the old ground, and a noise keeps the slope from looking smooth.
void ASimJPHeightField::LevelCircleRegion(const Toshi::TVector2& centre, float radiusZ, float radiusX, float height, float deformRatio,
                                          float noise)
{
    float noiseScale = 0.0078431377f * noise;           // 2 / 255: the texture's values are 0 to 255
    float doubleNoise = noise * 2.0f;
    float doubleNoiseScale = noiseScale * 2.0f;
    float level = height;
    if (level > sm_fMaxHeight)
    {
        level = sm_fMaxHeight;
    }
    if (level < sm_fMinHeight)
    {
        level = sm_fMinHeight;
    }
    bool withNoise = noise > 0.0f;
    float radiusXSq = radiusX * radiusX;
    float radiusZSq = radiusZ * radiusZ;
    float innerSq = radiusZSq > radiusXSq ? radiusXSq : radiusZSq;
    float outer = Toshi::TMath::Max(radiusZ, radiusX);
    float rise = 1.0f / deformRatio;
    float fall = -rise;
    float range = 37.0f * deformRatio;                  // 37 is the greatest difference in height
    outer += range;
    float outerSq = outer * outer;
    float up = sm_fMaxHeight - level;
    float down = level - sm_fMinHeight;
    float border = down > up ? down : up;
    border *= deformRatio;
    int left = (int)(centre.x - radiusX - border);
    int front = (int)(centre.y - radiusZ - border);
    int right = (int)(centre.x + radiusX + border);
    int back = (int)(centre.y + radiusZ + border);
    unsigned int startX = left < 0 ? 0 : left;
    unsigned int startZ = front < 0 ? 0 : front;
    unsigned int endX = right > (int)GetFieldSizeX() ? GetFieldSizeX() : right;
    unsigned int endZ = back > (int)GetFieldSizeZ() ? GetFieldSizeZ() : back;
    float axisRatioSq = radiusX / radiusZ;
    axisRatioSq *= axisRatioSq;

    LockMultipleBuffers();
    for (unsigned int sectionX = startX & ~15; sectionX <= endX; sectionX += 16)
    {
        for (unsigned int sectionZ = startZ & ~15; sectionZ <= endZ; sectionZ += 16)
        {
            int lastX = Toshi::TMath::Min(sectionX + 16, endX);
            int lastZ = Toshi::TMath::Min(sectionZ + 16, endZ);
            int firstZ = sectionZ < startZ ? startZ : sectionZ;
            int firstX = sectionX < startX ? startX : sectionX;
            for (int z = firstZ; z < lastZ; z++)
            {
                int textureZ = z >> 2;
                int offsetZ = (z & 3) * 4;
                for (int x = firstX; x < lastX; x++)
                {
                    Toshi::TVector2 offset;
                    offset.x = x;
                    offset.y = z;
                    offset.Subtract(centre);
                    float distance = offset.MagnitudeSq();
                    if (distance < innerSq)
                    {
                        if (withNoise)
                        {
                            APerlinNoise& texture = static_cast<ASimJPTerrain*>(m_pTerrain)->GetNoiseTexture();
                            unsigned char noiseValue = texture.GetCurSectionTextureValue(x >> 2, textureZ, (x & 3) * 4, offsetZ);
                            MultipleBuffersSetData(x, z, noiseValue * noiseScale + (level - noise));
                        }
                        else
                        {
                            MultipleBuffersSetData(x, z, level);
                        }
                    }
                    else
                    {
                        // The squared distance of the edge of the ellipse in this direction
                        offset.Multiply(offset);
                        float edge = (offset.x + offset.y) * radiusXSq / (offset.y * axisRatioSq + offset.x);
                        if (distance > edge)
                        {
                            if (distance <= outerSq)
                            {
                                edge = sqrt(distance) - sqrt(edge);     // from here on the distance from the edge
                                if (edge <= range)
                                {
                                    float ground = MultipleBuffersGetData(x, z);
                                    float difference = level - ground;
                                    float amount;
                                    if (ground < level)
                                    {
                                        amount = (edge * fall + level - ground) / fabs(difference);
                                    }
                                    else
                                    {
                                        amount = (ground - (edge * rise + level)) / fabs(difference);
                                    }
                                    if (amount > 0.0f)
                                    {
                                        amount = Toshi::TMath::Gain(0.75f, amount);
                                        float result = difference * amount + ground;
                                        if ((result > ground && result <= level) || (result < ground && result >= level))
                                        {
                                            if (withNoise)
                                            {
                                                float noiseAmount = 0.5f < amount ? 0.5f : amount;
                                                APerlinNoise& texture = static_cast<ASimJPTerrain*>(m_pTerrain)->GetNoiseTexture();
                                                unsigned char noiseValue = texture.GetCurSectionTextureValue(x >> 2, textureZ, (x & 3) * 4, offsetZ);
                                                result += (noiseValue * doubleNoiseScale - doubleNoise) * noiseAmount;
                                            }
                                            MultipleBuffersSetData(x, z, result);
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if (withNoise)
                            {
                                APerlinNoise& texture = static_cast<ASimJPTerrain*>(m_pTerrain)->GetNoiseTexture();
                                unsigned char noiseValue = texture.GetCurSectionTextureValue(x >> 2, textureZ, (x & 3) * 4, offsetZ);
                                MultipleBuffersSetData(x, z, noiseValue * noiseScale + (level - noise));
                            }
                            else
                            {
                                MultipleBuffersSetData(x, z, level);
                            }
                        }
                    }
                }
            }
        }
    }
    UnLockMultipleBuffers();
}

// The same for a rectangle. If the ground around it lies all above or all below the new height, the border that is looked at is only
// as wide as the slope to that side needs.
void ASimJPHeightField::LevelSquareRegion(const Toshi::TVector2& centre, unsigned int width, unsigned int depth, float height,
                                          float deformRatio, float noise)
{
    float level = height;
    if (level > sm_fMaxHeight)
    {
        level = sm_fMaxHeight;
    }
    if (level < sm_fMinHeight)
    {
        level = sm_fMinHeight;
    }
    int centreX = (int)centre.x;
    int halfWidth = width >> 1;
    int x0 = Toshi::TMath::Max(0, centreX - halfWidth);
    int centreZ = (int)centre.y;
    int halfDepth = depth >> 1;
    int z0 = Toshi::TMath::Max(0, centreZ - halfDepth);
    int x1 = Toshi::TMath::Min(centreX + halfWidth, (int)GetFieldSizeX() - 1);
    int z1 = Toshi::TMath::Min(centreZ + halfDepth, (int)GetFieldSizeZ() - 1);
    float noiseScale = 0.0078431377f * noise;
    float doubleNoise = noise * 2.0f;
    float doubleNoiseScale = noiseScale * 2.0f;
    bool withNoise = noise > 0.0f;

    bool below = GetHeight((unsigned int)x0, (unsigned int)z0) < level;
    bool sameSide = true;
    for (int x = x0; x < x1; x++)
    {
        if (GetHeight((unsigned int)x, (unsigned int)z0) < level)
        {
            if (below == false)
            {
                sameSide = false;
                break;
            }
        }
        else if (below == true)
        {
            sameSide = false;
            break;
        }
        if (GetHeight((unsigned int)x, (unsigned int)z1) < level)
        {
            if (below == false)
            {
                sameSide = false;
                break;
            }
        }
        else if (below == true)
        {
            sameSide = false;
            break;
        }
    }
    if (sameSide == true)
    {
        for (int z = z0 + 1; z < z1 - 1; z++)
        {
            if (GetHeight((unsigned int)x0, (unsigned int)z) < level)
            {
                if (below == false)
                {
                    sameSide = false;
                    break;
                }
            }
            else if (below == true)
            {
                sameSide = false;
                break;
            }
            if (GetHeight((unsigned int)x1, (unsigned int)z) < level)
            {
                if (below == false)
                {
                    sameSide = false;
                    break;
                }
            }
            else if (below == true)
            {
                sameSide = false;
                break;
            }
        }
    }

    float border;
    if (sameSide == true)
    {
        if (below == true)
        {
            border = ((float)fabs(level) - sm_fMinHeight) * deformRatio;
        }
        else
        {
            border = (sm_fMaxHeight - level) * deformRatio;
        }
    }
    else
    {
        float up = sm_fMaxHeight - level;
        float down = level - sm_fMinHeight;
        border = down > up ? down : up;
        border *= deformRatio;
    }
    int left = (int)(centre.x - border) - halfWidth;
    int front = (int)(centre.y - border) - halfDepth;
    int right = (int)(centre.x + border) + halfWidth;
    int back = (int)(centre.y + border) + halfDepth;
    unsigned int startX = left < 0 ? 0 : left;
    unsigned int startZ = front < 0 ? 0 : front;
    unsigned int endX = right > (int)GetFieldSizeX() ? GetFieldSizeX() : right;
    unsigned int endZ = back > (int)GetFieldSizeZ() ? GetFieldSizeZ() : back;

    LockMultipleBuffers();
    border *= border;                                   // from here on squared
    float rise = 1.0f / deformRatio;
    float fall = -rise;
    float halfSizeX = halfWidth;
    float halfSizeZ = halfDepth;
    for (unsigned int sectionX = startX & ~15; sectionX <= endX; sectionX += 16)
    {
        for (unsigned int sectionZ = startZ & ~15; sectionZ <= endZ; sectionZ += 16)
        {
            int lastX = Toshi::TMath::Min(sectionX + 16, endX);
            int lastZ = Toshi::TMath::Min(sectionZ + 16, endZ);
            int firstZ = sectionZ < startZ ? startZ : sectionZ;
            int firstX = sectionX < startX ? startX : sectionX;
            for (int z = firstZ; z < lastZ; z++)
            {
                for (int x = firstX; x < lastX; x++)
                {
                    if (x >= x0 && x <= x1 && z >= z0 && z <= z1)
                    {
                        if (withNoise)
                        {
                            APerlinNoise& texture = static_cast<ASimJPTerrain*>(m_pTerrain)->GetNoiseTexture();
                            unsigned char noiseValue = texture.GetCurSectionTextureValue(x >> 2, z >> 2, (x & 3) * 4, (z & 3) * 4);
                            MultipleBuffersSetData(x, z, noiseValue * noiseScale + (level - noise));
                        }
                        else
                        {
                            MultipleBuffersSetData(x, z, level);
                        }
                    }
                    else
                    {
                        Toshi::TVector2 offset;
                        offset.x = x;
                        offset.y = z;
                        offset.Subtract(centre);
                        offset.Abs();
                        if (offset.x > halfSizeX)
                        {
                            offset.x -= halfSizeX;
                        }
                        else
                        {
                            offset.x = 0.0f;
                        }
                        if (offset.y > halfSizeZ)
                        {
                            offset.y -= halfSizeZ;
                        }
                        else
                        {
                            offset.y = 0.0f;
                        }
                        float distance = offset.MagnitudeSq();
                        if (distance <= border)
                        {
                            float ground = MultipleBuffersGetData(x, z);
                            float difference = level - ground;
                            float climb = fabs(difference);
                            float reach = deformRatio * climb;
                            if (distance <= reach * reach)
                            {
                                distance = sqrt(distance);
                                float amount;
                                if (ground < level)
                                {
                                    amount = (distance * fall + level - ground) / climb;
                                }
                                else
                                {
                                    amount = (ground - (distance * rise + level)) / climb;
                                }
                                if (amount > 0.0f)
                                {
                                    amount = Toshi::TMath::Gain(0.75f, amount);
                                    float result = difference * amount + ground;
                                    if ((result >= ground && result <= level) || (result <= ground && result >= level))
                                    {
                                        amount = 0.5f < amount ? 0.5f : amount;
                                        APerlinNoise& texture = static_cast<ASimJPTerrain*>(m_pTerrain)->GetNoiseTexture();
                                        unsigned char noiseValue = texture.GetCurSectionTextureValue(x >> 2, z >> 2, (x & 3) * 4, (z & 3) * 4);
                                        MultipleBuffersSetData(x, z, (noiseValue * doubleNoiseScale - doubleNoise) * amount + result);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    UnLockMultipleBuffers();
}

// Raises a mountain around centre, or digs a hole if height is negative: a fractal that is laid over the ground wherever it is higher
// (lower) than that. slope is the width of the mountain for each unit of its height.
void ASimJPHeightField::CreateMountain(const Toshi::TVector2& centre, float height, float slope)
{
    float ground = GetHeight((unsigned int)centre.x, (unsigned int)centre.y);
    float top = height + ground;
    if (height > 0.0f)
    {
        if (top > sm_fMaxHeight)
        {
            height = -(ground - sm_fMaxHeight);
        }
        if (height < 0.0f)
        {
            return;
        }
    }
    else
    {
        if (top < sm_fMinHeight)
        {
            height = -(ground - sm_fMinHeight);
        }
        if (height > 0.0f)
        {
            return;
        }
    }

    float range;
    if (height > 0.0f)
    {
        range = ((float)fabs(top) - sm_fMinHeight) * slope;
    }
    else
    {
        range = (sm_fMaxHeight - top) * slope;
    }
    int radius = (int)fabs(range);
    if (radius != 0)
    {
        ASimJPHeightFieldGeneration generation(radius * 2, radius * 2);
        generation.EnableScratchPad();
        generation.SetAllZero();
        generation.SwapBuffers();
        generation.SetAllZero();
        generation.m_unk20 = -100.0f;
        generation.CreateMountain(4, 0, 0, radius * 2 - 1, 0.5f / slope, 1.0f, false, true);
        // The original reads all the heights here and once more below, and does nothing with them
        int column;
        int row;
        for (column = 0; column < generation.m_sWidth; column++)
        {
            for (row = 0; row < generation.m_sHeight; row++)
            {
                generation.GetData(column, row);
            }
        }
        if (height < 0.0f)
        {
            generation.Scale(-1.0f);
            generation.TranslateHeight(sm_fMaxHeight);
        }
        else
        {
            generation.TranslateHeight(sm_fMinHeight);
        }
        for (column = 0; column < generation.m_sWidth; column++)
        {
            for (row = 0; row < generation.m_sHeight; row++)
            {
                generation.GetData(column, row);
            }
        }

        int offsetX = -((int)centre.x - radius);
        int offsetZ = -((int)centre.y - radius);
        unsigned int firstSectionX = (int)(centre.x - radius) >> 4;
        unsigned int firstSectionZ = (int)(centre.y - radius) >> 4;
        if (firstSectionX >= GetFieldSizeX())
        {
            firstSectionX = 0;
        }
        if (firstSectionZ >= GetFieldSizeZ())
        {
            firstSectionZ = 0;
        }
        unsigned int lastSectionX = (int)(centre.x + radius) >> 4;
        unsigned int lastSectionZ = (int)(centre.y + radius) >> 4;
        if (lastSectionX >= GetFieldSizeX())
        {
            lastSectionX = GetFieldSizeX() - 1;
        }
        if (lastSectionZ >= GetFieldSizeZ())
        {
            // The original takes the size in x here too
            lastSectionZ = GetFieldSizeX() - 1;
        }
        for (unsigned int sectionZ = firstSectionZ; sectionZ <= lastSectionZ; sectionZ++)
        {
            for (unsigned int sectionX = firstSectionX; sectionX <= lastSectionX; sectionX++)
            {
                unsigned int startX = sectionX == firstSectionX ? (int)centre.x - radius - sectionX * 16 : 0;
                unsigned int startZ = sectionZ == firstSectionZ ? (int)centre.y - radius - sectionZ * 16 : 0;
                unsigned int endX = sectionX == lastSectionX ? (int)centre.x + radius - sectionX * 16 : 16;
                unsigned int endZ = sectionZ == lastSectionZ ? (int)centre.y + radius - sectionZ * 16 : 16;
                Toshi::THeightFieldBuffer* buffer = m_pTerrain->LockBuffer(sectionX, sectionZ);
                m_pTerrain->GetSection(sectionX, sectionZ)->SetDirty(true);
                int dataX = sectionX * 16 + offsetX;
                int dataZ = sectionZ * 16 + offsetZ;
                for (unsigned int x = startX; x < endX; x++)
                {
                    for (unsigned int z = startZ; z < endZ; z++)
                    {
                        if (height < 0.0f)
                        {
                            if (generation.GetData(x + dataX, z + dataZ) < GetHeight(x + sectionX * 16, z + sectionZ * 16))
                            {
                                buffer->m_afHeights[z * 16 + x] = generation.GetData(x + dataX, z + dataZ);
                            }
                        }
                        else if (GetHeight(x + sectionX * 16, z + sectionZ * 16) < generation.GetData(x + dataX, z + dataZ))
                        {
                            buffer->m_afHeights[z * 16 + x] = generation.GetData(x + dataX, z + dataZ);
                        }
                    }
                }
                m_pTerrain->UnlockBuffer(buffer);
            }
        }
    }
}

// Makes the ground of a rectangle into terrain of one type (hills for 0 and 1, a slope to the water for 2, a lake for 3): a noise around
// the given height, blended into the old ground over the widths that CalcBlendArea works out for each row and column.
void ASimJPHeightField::CreateTerrain(TERRAIN_TYPE type, unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float height,
                                      float slope)
{
    float amplitude = 4.5f;
    float base = 7.5f;
    float target = 12.0f;
    switch (type)
    {
    case 0:
        target = height;
        amplitude = 0.5f * (height - 6.0f);
        base = amplitude + 6.0f;
        break;
    case 1:
        target = height;
        amplitude = (height - 3.0f) * 0.5f;
        base = amplitude + 3.0f;
        break;
    case 2:
    {
        target = height;
        float lowest = height - 1.5f;
        amplitude = 0.5f * (height - lowest);
        base = lowest + amplitude;
        break;
    }
    case 3:
    {
        target = height;
        float lowest = height;
        amplitude = (height - lowest) * 0.5f;
        base = amplitude + lowest;
        break;
    }
    }
    CalcBlendArea(type, x0, z0, x1, z1, target, slope);

    switch (type)
    {
    case 0:
        amplitude = 0.2f * target;
        base = 0.8f * target;
        break;
    case 1:
        amplitude = 0.2f * target;
        base = 0.8f * target;
        break;
    case 2:
        amplitude = 0.1f * target;
        base = 0.9f * target;
        break;
    case 3:
        amplitude = s_fLakeNoise * target;
        base = (1.0f - s_fLakeNoise) * target;
        break;
    }

    APerlinNoise noise(0x9F44D);
    APerlinNoise detail(0x9F44D);
    switch (type)
    {
    case 0:
        noise.InitializePerlinNoise(1, 60.4f, 0.01f, 0.0f, 0.0f, GetFieldSizeX() * 0.0005f, GetFieldSizeZ() * 0.0005f, 2000.0f, 2000.0f);
        detail.InitializePerlinNoise(1, 400.4f, 0.1f, 0.0f, 0.0f, GetFieldSizeX() * 0.0005f, GetFieldSizeZ() * 0.0005f, 2000.0f, 2000.0f);
        break;
    case 3:
        noise.InitializePerlinNoise(1, 200.4f, 0.01f, 0.0f, 0.0f, GetFieldSizeX() * 0.0005f, GetFieldSizeZ() * 0.0005f, 2000.0f, 2000.0f);
        break;
    case 2:
        noise.InitializePerlinNoise(1, 70.4f, 0.01f, 0.0f, 0.0f, GetFieldSizeX() * 0.0005f, GetFieldSizeZ() * 0.0005f, 2000.0f, 2000.0f);
        break;
    case 1:
        noise.InitializePerlinNoise(1, 50.4f, 0.01f, 0.0f, 0.0f, GetFieldSizeX() * 0.0005f, GetFieldSizeZ() * 0.0005f, 2000.0f, 2000.0f);
        break;
    }

    LockMultipleBuffers();
    unsigned int firstX = x0 + 1;
    unsigned int firstSectionX = firstX >> 4;
    unsigned int firstZ = z0 + 1;
    unsigned int firstSectionZ = firstZ >> 4;
    unsigned int lastSectionX = x1 >> 4;
    unsigned int lastSectionZ = z1 >> 4;
    bool nearX0 = false;            // which edge the point is blended to
    bool nearZ0 = false;
    for (unsigned int sectionZ = firstSectionZ; sectionZ <= lastSectionZ; sectionZ++)
    {
        for (unsigned int sectionX = firstSectionX; sectionX <= lastSectionX; sectionX++)
        {
            for (unsigned int z = sectionZ == firstSectionZ ? firstZ : sectionZ * 16;
                 z < (sectionZ == lastSectionZ ? z1 : (sectionZ + 1) * 16); z++)
            {
                unsigned int blendX0 = GetBlendXStart(z);
                unsigned int blendX1 = GetBlendXEnd(z);
                for (unsigned int x = sectionX == firstSectionX ? firstX : sectionX * 16;
                     x < (sectionX == lastSectionX ? x1 : (sectionX + 1) * 16); x++)
                {
                    unsigned int blendZ0 = GetBlendZStart(x);
                    unsigned int blendZ1 = GetBlendZEnd(x);

                    // How much of the new ground there is: 1 inside, down to 0 at the edges
                    bool blendZ = true;
                    float amountZ;
                    float other;
                    if (z > blendZ1)
                    {
                        nearZ0 = false;
                        amountZ = 1.0f - (float)(z - blendZ1) / (float)(z1 - blendZ1);
                        if (z < blendZ0)
                        {
                            other = (float)(z - z0) / (float)(blendZ0 - z0);
                            if (other < amountZ)
                            {
                                nearZ0 = true;
                                amountZ = other;
                            }
                        }
                    }
                    else if (z < blendZ0)
                    {
                        nearZ0 = true;
                        amountZ = (float)(z - z0) / (float)(blendZ0 - z0);
                    }
                    else
                    {
                        blendZ = false;
                        amountZ = 1.0f;
                    }
                    bool blend;
                    float amountX;
                    if (x > blendX1)
                    {
                        nearX0 = false;
                        blend = true;
                        amountX = -1.0f / (float)(x1 - blendX1) * (float)(x - blendX1) + 1.0f;
                        if (x < blendX0)
                        {
                            other = 1.0f / (float)(blendX0 - x0) * (float)(x - x0);
                            if (other < amountX)
                            {
                                nearX0 = true;
                                amountX = other;
                            }
                        }
                    }
                    else if (x < blendX0)
                    {
                        nearX0 = true;
                        blend = true;
                        amountX = (float)(x - x0) * (1.0f / (float)(blendX0 - x0));
                    }
                    else
                    {
                        blend = blendZ;
                        amountX = 1.0f;
                    }

                    float result;
                    float ground;
                    float amount;
                    if (type == 0)
                    {
                        result = noise.GetPerlinNoise(x, z) * amplitude + base;
                        result += detail.GetPerlinNoise(x, z) * 2.0f;
                        ground = MultipleBuffersGetData(x, z);
                        amountZ *= amountX;
                        result *= amountZ;
                        if (result < ground)
                        {
                            result = ground;
                        }
                        if (blend)
                        {
                            MultipleBuffersSetData(x, z, Toshi::TMath::LERP(ground, result, Toshi::TMath::Gain075(amountZ)));
                        }
                        else
                        {
                            MultipleBuffersSetData(x, z, result);
                        }
                    }
                    else if (((type == 2 || type == 3) && static_cast<ASimJPTerrain*>(m_pTerrain)->IsRoad(x, z) != true) || type == 1)
                    {
                        float level = noise.GetPerlinNoise(x, z) * amplitude + base;
                        ground = MultipleBuffersGetData(x, z);
                        if (type == 3 && ground <= s_fLakeHeight)
                        {
                            continue;
                        }
                        if (ground < level)
                        {
                            result = amountZ * amountX * level;
                            if (result < ground)
                            {
                                continue;
                            }
                        }
                        else
                        {
                            // The old ground is higher: it may stay as steep as the slope allows
                            float gapX;
                            if (x > blendX1)
                            {
                                gapX = (float)x - (float)blendX1;
                                if (x < blendX0)
                                {
                                    gapX = Toshi::TMath::Max(gapX, (float)blendX0 - (float)x);
                                }
                            }
                            else if (x < blendX0)
                            {
                                gapX = (float)blendX0 - (float)x;
                            }
                            else
                            {
                                gapX = 0.0f;
                            }
                            float gapZ;
                            if (z > blendZ1)
                            {
                                gapZ = (float)z - (float)blendZ1;
                                if (z < blendZ0)
                                {
                                    gapZ = Toshi::TMath::Max(gapZ, (float)blendZ0 - (float)z);
                                }
                            }
                            else if (z < blendZ0)
                            {
                                gapZ = (float)blendZ0 - (float)z;
                            }
                            else
                            {
                                gapZ = 0.0f;
                            }
                            result = Toshi::TMath::Max(gapX, gapZ) / slope + level;
                            if (result > ground)
                            {
                                continue;
                            }
                        }

                        if (type == 3)
                        {
                            if (blend)
                            {
                                float blended = Toshi::TMath::LERP(ground, result, Toshi::TMath::Gain075(amountZ * amountX));
                                blended = Toshi::TMath::Min(ground, blended);
                                MultipleBuffersSetData(x, z, Toshi::TMath::Max(blended, s_fLakeHeight));
                            }
                            else
                            {
                                MultipleBuffersSetData(x, z, s_fLakeHeight);
                            }
                        }
                        else if (type == 2)
                        {
                            if (blend == true)
                            {
                                float edge = nearX0 ? GetHeight(x0, z) : GetHeight(x1, z);
                                if (blendZ)
                                {
                                    float edgeZ = nearZ0 ? GetHeight(x, z0) : GetHeight(x, z1);
                                    edge = Toshi::TMath::Min(edge, edgeZ);
                                }
                                amount = Toshi::TMath::Gain075(amountZ * amountX);
                                if (edge <= 0.0f)
                                {
                                    result = Toshi::TMath::LERP(edge, result, amount);
                                    if (result < height && result < ground)
                                    {
                                        result = Toshi::TMath::Min(ground, height);
                                    }
                                }
                            }
                            else
                            {
                                amount = 1.0f;
                            }
                            if (result < 0.0f)
                            {
                                if (result < ground)
                                {
                                    result = ground;
                                }
                                else if (amount <= s_fShoreBlend)
                                {
                                    result = Toshi::TMath::LERP(result, s_fLakeHeight, amount / s_fShoreBlend);
                                }
                                else
                                {
                                    result = s_fLakeHeight;
                                }
                            }
                            MultipleBuffersSetData(x, z, result);
                        }
                        else if (blend)
                        {
                            amount = Toshi::TMath::Gain075(amountZ * amountX);
                            MultipleBuffersSetData(x, z, Toshi::TMath::LERP(ground, result, amount));
                        }
                        else
                        {
                            MultipleBuffersSetData(x, z, result);
                        }
                    }
                }
            }
        }
    }
    UnLockMultipleBuffers();
}

// How far the blend reaches into the area from each edge, for every row and every column: as many points as the difference between the
// ground at the edge and the new height needs with the given slope.
void ASimJPHeightField::CalcBlendArea(TERRAIN_TYPE type, unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float& target,
                                      float slope)
{
    m_uiBlendOriginZ = x0;
    m_uiBlendOriginX = z0;
    m_unk1FC = x1;
    m_unk200 = z1;
    // the ground at the four edges
    float left = 1000.0f;
    float right = 1000.0f;
    float back = 1000.0f;
    float front = 1000.0f;
    int i;
    unsigned int z;
    for (z = z0, i = 0; z <= z1; z++, i++)
    {
        float leftGround = GetHeight(x0, z);
        left = leftGround;
        float rightGround = GetHeight(x1, z);
        right = rightGround;
        if (type == 2)
        {
            if (left < -1.2f)
            {
                left = Toshi::TMath::Min(s_fLowestWaterEdge, left);
            }
            if (right < -1.2f)
            {
                right = Toshi::TMath::Min(s_fLowestWaterEdge, right);
            }
        }
        m_ausBlendXStart[i] = x0;
        m_ausBlendXEnd[i] = x1;
        if (leftGround > target)
        {
            m_ausBlendXStart[i] = x0 + (unsigned int)((leftGround - target) * slope);
        }
        if (rightGround > target)
        {
            m_ausBlendXEnd[i] = x1 - (unsigned int)((rightGround - target) * slope);
        }
        if (left < target)
        {
            m_ausBlendXStart[i] = Toshi::TMath::Max((unsigned short)(x0 + (unsigned int)((target - left) * slope)), m_ausBlendXStart[i]);
        }
        if (right < target)
        {
            m_ausBlendXEnd[i] = Toshi::TMath::Min((unsigned short)(x1 - (unsigned int)((target - right) * slope)), m_ausBlendXEnd[i]);
        }
    }
    unsigned int x;
    for (x = x0, i = 0; x <= x1; x++, i++)
    {
        float backGround = GetHeight(x, z1);
        back = backGround;
        float frontGround = GetHeight(x, z0);
        front = frontGround;
        if (type == 2)
        {
            if (back < -1.2f)
            {
                back = Toshi::TMath::Min(s_fLowestWaterEdge, back);
            }
            if (front < -1.2f)
            {
                front = Toshi::TMath::Min(s_fLowestWaterEdge, front);
            }
        }
        m_ausBlendZStart[i] = z0;
        m_ausBlendZEnd[i] = z1;
        if (frontGround > target)
        {
            m_ausBlendZStart[i] = z0 + (unsigned int)((frontGround - target) * slope);
        }
        if (backGround > target)
        {
            m_ausBlendZEnd[i] = z1 - (unsigned int)((backGround - target) * slope);
        }
        if (front < target)
        {
            m_ausBlendZStart[i] = Toshi::TMath::Max((unsigned short)(z0 + (unsigned int)((target - front) * slope)), m_ausBlendZStart[i]);
        }
        if (back < target)
        {
            m_ausBlendZEnd[i] = Toshi::TMath::Min((unsigned short)(z1 - (unsigned int)((target - back) * slope)), m_ausBlendZEnd[i]);
        }
    }
}
