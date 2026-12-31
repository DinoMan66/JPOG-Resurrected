// ASimJPTerrain: tests of a region of the park for buildings and for even ground.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"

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

bool ASimJPTerrain::IsBuildingInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const
{
    unsigned int temp;

    if (x1 < x0)
    {
        temp = x0;
        x0 = x1;
        x1 = temp;
    }
    if (z1 < z0)
    {
        temp = z0;
        z0 = z1;
        z1 = temp;
    }

    for (unsigned int z = z0; z < z1; z += s_uiTerrainUIBlockSize)
    {
        unsigned int sectionZ = z / 16;
        for (unsigned int x = x0; x < x1; x += s_uiTerrainUIBlockSize)
        {
            unsigned int sectionX = x / 16;
            unsigned int localX = x - sectionX * 16;
            unsigned int localZ = z - sectionZ * 16;
            unsigned int flags = GetSectionFlags(sectionX, sectionZ);

            if (localX < 8)
            {
                if (localZ < 8)
                {
                    flags = GetBLUIFromFlags(flags);
                    if (flags == s_uiBuilding || flags == s_uiFreeBuilding || flags == s_uiFence || flags >= s_uiFreeBuildingHighRectBL)
                    {
                        return true;
                    }
                }
                else
                {
                    flags = GetTLUIFromFlags(flags);
                    if (flags == s_uiBuilding || flags == s_uiFreeBuilding || flags == s_uiFence || flags >= s_uiFreeBuildingHighRectBL)
                    {
                        return true;
                    }
                }
            }
            else if (localZ < 8)
            {
                flags = GetBRUIFromFlags(flags);
                if (flags == s_uiBuilding || flags == s_uiFreeBuilding || flags == s_uiFence || flags >= s_uiFreeBuildingHighRectBL)
                {
                    return true;
                }
            }
            else
            {
                flags = GetTRUIFromFlags(flags);
                if (flags == s_uiBuilding || flags == s_uiFreeBuilding || flags == s_uiFence || flags >= s_uiFreeBuildingHighRectBL)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

// Bits 0 to 3: the corners of the section where no grass grows (paths, fences and buildings).  All four when the section lies below the water
unsigned int ASimJPTerrain::ComputeGrassMask(Toshi::TTerrainSection* pSection)
{
    if (pSection->GetMaxHeight() - 2.0f <= 0.0f)
    {
        return 0xF;
    }
    unsigned int mask = 0;
    unsigned int flags = pSection->GetFlags();
    unsigned int corner = GetBLUIFromFlags(flags);
    if (corner == s_uiFence || corner == s_uiRoad || corner == s_uiSafariPoint || IsBuildingFlag(corner))
    {
        mask = 1;
    }
    corner = GetBRUIFromFlags(flags);
    if (corner == s_uiFence || corner == s_uiRoad || corner == s_uiSafariPoint || IsBuildingFlag(corner))
    {
        mask |= 2;
    }
    corner = GetTLUIFromFlags(flags);
    if (corner == s_uiFence || corner == s_uiRoad || corner == s_uiSafariPoint || IsBuildingFlag(corner))
    {
        mask |= 4;
    }
    corner = GetTRUIFromFlags(flags);
    if (corner == s_uiFence || corner == s_uiRoad || corner == s_uiSafariPoint || IsBuildingFlag(corner))
    {
        mask |= 8;
    }
    return mask;
}
