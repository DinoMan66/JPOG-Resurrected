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
