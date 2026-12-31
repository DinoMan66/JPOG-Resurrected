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

void ASimJPTerrain::PlaceBuildingRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                                        bool bOverwrite)
{
    if (bOverwrite)
        PlaceRegion(x0, z0, x1, z1, s_uiBuilding, true);
    else
        PlaceBuildingOverFence(x0, z0, x1, z1);
}

// The flags of a building region follow from how many of the four footprint cells of a UI block are obstructed
void ASimJPTerrain::PlaceBuildingRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                                        ATerrainFootprintObstructionData& data)
{
    // by the number of obstructed cells
    unsigned int flags[5] = { s_uiFreeBuilding, s_uiPartialObstructedBuilding, s_uiPartialObstructedBuilding, s_uiPartialObstructedBuilding,
                              s_uiBuilding };
    unsigned int startX = (x0 & ~7u) + 4;
    int row = 0;
    for (unsigned int z = (z0 & ~7u) + 4; z < z1; z += 8)
    {
        int column = 0;
        for (unsigned int x = startX; x < x1; x += 8)
        {
            int count = data.m_aabObstructed[column][row] + data.m_aabObstructed[column + 1][row] + data.m_aabObstructed[column][row + 1]
                        + data.m_aabObstructed[column + 1][row + 1];
            SetUIFlags(x, z, flags[count]);
            column += 2;
        }
        row += 2;
    }
}
