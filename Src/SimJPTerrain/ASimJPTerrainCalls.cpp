// ASimJPTerrain: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"
#include "ASimJPHeightField.h"
#include "TNewDelete.h"

const unsigned int ASimJPTerrain::s_uiNumBitsPerUI = 5;
const unsigned int ASimJPTerrain::s_uiUIMask = 31;
const unsigned int ASimJPTerrain::s_uiTLUIShift = 10;
const unsigned int ASimJPTerrain::s_uiTRUIShift = 15;
const unsigned int ASimJPTerrain::s_uiBLUIShift = 20;
const unsigned int ASimJPTerrain::s_uiBRUIShift = 25;
const unsigned int ASimJPTerrain::s_uiBuilding = 1;
const unsigned int ASimJPTerrain::s_uiFreeBuilding = 2;
const unsigned int ASimJPTerrain::s_uiFence = 3;
const unsigned int ASimJPTerrain::s_uiPaleoTree = 4;
const unsigned int ASimJPTerrain::s_uiModernTree = 5;
const unsigned int ASimJPTerrain::s_uiRoad = 6;
const unsigned int ASimJPTerrain::s_uiWater = 7;
const unsigned int ASimJPTerrain::s_uiSafariPoint = 8;
const unsigned int ASimJPTerrain::s_uiDirtyRoad = 9;
const unsigned int ASimJPTerrain::s_uiRoadWithBench = 10;
const unsigned int ASimJPTerrain::s_uiDirtyRoadWithBench = 11;
const unsigned int ASimJPTerrain::s_uiRoadWithBin = 12;
const unsigned int ASimJPTerrain::s_uiDirtyRoadWithBin = 13;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectBL = 14;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectBR = 15;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectTL = 16;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectTR = 17;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusBL = 18;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusBR = 19;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusTL = 20;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusTR = 21;
const unsigned int ASimJPTerrain::s_uiPartialObstructedBuilding = 22;
const unsigned int ASimJPTerrain::s_uiRoad4Mask = 0x0C631800;       // s_uiRoad in all four UI fields
const unsigned int ASimJPTerrain::s_uiSerialise4Mask = 0xF9CE73FF;  // clears s_uiFence in all four UI fields
const unsigned int ASimJPTerrain::TerrainSectionGrass = 0x40000000;
const unsigned int ASimJPTerrain::TerrainSectionIsActive = 0x80000000;
const unsigned int ASimJPTerrain::s_uiTerrainUIBlockSize = 8;
const unsigned int ASimJPTerrain::s_uiTerrainUIShift = 3;

// Marks every block of the region as a building, except the blocks that hold a fence
void ASimJPTerrain::PlaceBuildingOverFence(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    // the middle of the first block
    unsigned int startX = (x0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    unsigned int startZ = (z0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    for (unsigned int z = startZ; z < z1; z += s_uiTerrainUIBlockSize)
        for (unsigned int x = startX; x < x1; x += s_uiTerrainUIBlockSize)
            if (GetUIFlags(x, z) != s_uiFence)
                SetUIFlags(x, z, s_uiBuilding);
}

// A tall free-standing building fills its blocks with consecutive flags, starting at the first
// rectangle (shape 1) or plus (shape 2) flag
void ASimJPTerrain::PlaceBuildingRegionFreeHigh(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                                                int shape)
{
    unsigned int firstX = (x0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    unsigned int z = (z0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    unsigned int flags = 0;

    if (shape == 1)
        flags = s_uiFreeBuildingHighRectBL;
    else if (shape == 2)
        flags = s_uiFreeBuildingHighPlusBL;

    for (; z < z1; z += s_uiTerrainUIBlockSize)
        for (unsigned int x = firstX; x < x1; x += s_uiTerrainUIBlockSize)
        {
            SetUIFlags(x, z, flags);
            flags++;
        }
}

void ASimJPTerrain::ClearRegionLeaveFence(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    // the middle of the first block
    unsigned int startX = (x0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    unsigned int startZ = (z0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    for (unsigned int z = startZ; z < z1; z += s_uiTerrainUIBlockSize)
        for (unsigned int x = startX; x < x1; x += s_uiTerrainUIBlockSize)
            if (GetUIFlags(x, z) != s_uiFence)
                SetUIFlags(x, z, 0);
}

void ASimJPTerrain::ClearTreesInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    // the middle of the first block
    unsigned int startX = (x0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    unsigned int startZ = (z0 & ~(s_uiTerrainUIBlockSize - 1)) + s_uiTerrainUIBlockSize / 2;
    for (unsigned int z = startZ; z < z1; z += s_uiTerrainUIBlockSize)
        for (unsigned int x = startX; x < x1; x += s_uiTerrainUIBlockSize)
            if (IsTree(x, z))
                SetUIFlags(x, z, 0);
}

// Fences are not saved with the terrain: they are cleared from every section before the height
// field is read back. Always returns false.
bool ASimJPTerrain::Deserialise(Toshi::TFile* pFile)
{
    for (unsigned int sectionZ = 0; sectionZ < GetHeightField()->GetFieldSectionsZ(); sectionZ++)
        for (unsigned int sectionX = 0; sectionX < GetHeightField()->GetFieldSectionsX(); sectionX++)
        {
            Toshi::TTerrainSection* pSection = GetSection(sectionX, sectionZ);
            if (pSection)
            {
                DeactivateTerrainSection(pSection);
                pSection->SetFlags(pSection->GetFlags() & s_uiSerialise4Mask);
            }
        }

    ResetSections();
    GetHeightField()->Deserialise(pFile);
    UpdateQuadTree(0, 0, GetHeightField()->GetFieldSectionsX(), GetHeightField()->GetFieldSectionsZ());
    UpdateWaterDepth();
    RefreshGrassFlags(0, 0, GetHeightField()->GetFieldSizeX() - 1, GetHeightField()->GetFieldSizeZ() - 1);
    return false;
}

// The strata value of a sample: a noise value scaled by the height band the sample is in (deep water, shore,
// hills, mountains); above m_unk67C a second, finer noise is blended in over m_unk680 of height.
float ASimJPTerrain::ComputeStrataPoint(unsigned int x, unsigned int z)
{
    if (x >= GetSizeX() || z >= GetSizeZ())
    {
        return 0.0f;
    }
    float height = GetHeight(x, z);
    unsigned int sectionX = x >> 4;
    int localX = x - sectionX;
    unsigned int sectionZ = z >> 4;
    int localZ = z - sectionZ;
    unsigned char noise = m_oNoiseTexture.GetCurSectionTextureValue(sectionX, sectionZ, localX, localZ);
    if (height < m_fDeepWaterHeight)
    {
        return m_unk688 * noise + m_unk68C;
    }
    if (height >= m_fHillsHeight)
    {
        if (height > m_unk67C)
        {
            float blend = (height - m_unk67C) / m_unk680;
            float value;
            if (blend < 1.0f)
            {
                unsigned char fine = m_oNoiseTexture.GetCurSectionTextureValue(sectionX * 2, sectionZ * 2, localX * 2, localZ * 2);
                value = (1.0f - blend) * (m_unk698 * noise + m_unk69C) + m_unk6AC + fine * m_unk6A8 * blend;
            }
            else
            {
                unsigned char fine = m_oNoiseTexture.GetCurSectionTextureValue(sectionX * 2, sectionZ * 2, localX * 2, localZ * 2);
                value = fine * m_unk6A8 + m_unk6AC;
            }
            return value > 1.0f ? 1.0f : value;
        }
        float value = m_unk698 * noise + m_unk69C;
        if (height < m_unk66C)
        {
            value = (1.0f - (m_unk66C - height)) * value;
            if (value < m_unk690)
            {
                value = m_unk690;
            }
        }
        return value;
    }
    return m_unk690;
}

// The strata of a section's 17 x 17 samples (every step-th one at the given LOD), from the cached heights and
// the section's noise texture, with the same height bands as ComputeStrataPoint.
void ASimJPTerrain::ComputeStrataBuffer(Toshi::TStrataFieldBuffer& buffer, unsigned int sectionX, unsigned int sectionZ,
                                        unsigned int lod, unsigned int)
{
    CacheSectionHeights(sectionX, sectionZ);
    float mountainScale = 1.0f / m_unk680;
    float shoreScale = 1.0f / (m_fHillsHeight - m_fDeepWaterHeight);
    float hillScale = 1.0f / (m_unk66C - m_fHillsHeight);
    unsigned char* noise = m_oNoiseTexture.GetSectionTexture(sectionX, sectionZ);
    int step = 1 << lod;
    float* heights = GetHeightCache();
    for (unsigned int z = 0; z < 17; z += step)
    {
        int index = z * 17;
        unsigned char* noiseValue = noise + index;
        float* height = heights + GetHeightCacheWidth() * z + GetHeightCacheWidth() + 1;
        for (unsigned int x = 0; x < 17; x += step)
        {
            float sample = *height;
            float value;
            if (sample >= m_fHillsHeight)
            {
                if (sample > m_unk67C)
                {
                    float blend = (sample - m_unk67C) * mountainScale;
                    unsigned char fine = m_oNoiseTexture.GetCurSectionTextureValue(sectionX * 2, sectionZ * 2, x * 2, z * 2);
                    value = 1.0f;
                    if (blend < 1.0f)
                    {
                        value = (1.0f - blend) * (*noiseValue * m_unk698 + m_unk69C) + blend * (fine * m_unk6A8 + m_unk6AC);
                        if (value > 1.0f)
                        {
                            value = 1.0f;
                        }
                    }
                }
                else
                {
                    value = *noiseValue * m_unk698 + m_unk69C;
                    if (sample < m_unk66C)
                    {
                        value = (sample - m_fHillsHeight) * hillScale * value;
                        if (value < m_unk690)
                        {
                            value = m_unk690;
                        }
                    }
                }
            }
            else
            {
                value = *noiseValue * m_unk688 + m_unk68C;
                if (sample > m_fDeepWaterHeight)
                {
                    float blend = (sample - m_fDeepWaterHeight) * shoreScale;
                    value = m_unk690 * blend + (1.0f - blend) * value;
                }
            }
            buffer.m_aucStrata[index] = (unsigned char)(value * 253.0f);
            height += step;
            noiseValue += step;
            index += step;
        }
    }
}

// The light on a section's 17 x 17 samples: the first value from the slope against the sun, the second the
// flatness above m_unk6C4 (brighter where the noise is low) or the depth of the water below it.
void ASimJPTerrain::ComputeShadowBuffer(Toshi::TShadowFieldBuffer& buffer, unsigned int sectionX, unsigned int sectionZ,
                                        unsigned int lod, unsigned int)
{
    CacheSectionHeights(sectionX, sectionZ);
    double depthScale = 255.0f / m_unk6C4;
    unsigned char* noise = m_oNoiseTexture.GetSectionTexture(sectionX + 13, sectionZ + 5);
    float* heights = GetHeightCache();
    int row = GetHeightCacheWidth();
    int step = 1 << lod;
    for (unsigned int z = 1; z < 18; z += step)
    {
        float* height = heights + row + 1;
        int index = z * 17 - 17;
        unsigned char* noiseValue = noise + index;
        for (unsigned int x = 1; x <= 17; x += step)
        {
            float sample = *height;
            int width = GetHeightCacheWidth();
            // the normal is the cross product of the slope along x, (2, dx, 0), and the slope along z, (0, dz, 2)
            Toshi::TVector3 slopeX(2.0f, (sample - height[1]) - (sample - height[-1]), 0.0f);
            Toshi::TVector3 slopeZ(0.0f, height[-width] - height[width], 2.0f);
            Toshi::TVector4 normal;
            normal.x = slopeX.y * slopeZ.z - slopeX.z * slopeZ.y;
            normal.y = slopeX.z * slopeZ.x - slopeX.x * slopeZ.z;
            normal.z = slopeX.x * slopeZ.y - slopeX.y * slopeZ.x;
            normal.Normalise();
            float light = normal.z * s_vSunlight.z + normal.y * s_vSunlight.y;
            if (light < 0.0f)
            {
                light = 0.0f;
            }
            buffer.m_aucShadow[index] = (unsigned char)(light * light * light * 255.0f);
            unsigned char second;
            if (sample >= m_unk6C4)
            {
                second = (unsigned char)(normal.y * normal.y * normal.y * normal.y * 255.0f);
                if (*noiseValue < 100)
                {
                    second += *noiseValue * 2 + 56;
                }
            }
            else if (sample > 0.0f)
            {
                second = (unsigned char)(sample * depthScale);
            }
            else
            {
                second = 0;
            }
            buffer.m_aucShadow2[index] = second;
            height += step;
            noiseValue += step;
            index += step;
        }
        row += GetHeightCacheWidth() * step;
    }
}
