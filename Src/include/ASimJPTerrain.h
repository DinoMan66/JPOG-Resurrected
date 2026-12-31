// ASimJPTerrain (SimJPTerrain.dll, Z:\Projects\SimJP\Source\World\ASimJPTerrain.cpp): the park's
// TTerrainInterface. Owns an ASimJPHeightField and keeps "UI flags" per 8x8 block of the field
// (what is built or growing there: building, fence, tree, road, water, ...); a 16x16 terrain section
// keeps four of them (top/bottom, left/right), s_uiNumBitsPerUI bits each, in its section flags.
// 0x6D0 bytes (CreateObject).
#ifndef ASIMJPTERRAIN_H
#define ASIMJPTERRAIN_H
#include "SimJPTerrainAPI.h"
#include "TTerrainInterface.h"
#include "APerlinNoise.h"

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi {
class TKernelInterface;
class TCString;
}
class ASimJPHeightFieldGeneration;
// the cells of a building's footprint that something stands on
struct ATerrainFootprintObstructionData
{
    /* 0x00 */ bool m_aabObstructed[16][16];            // name and row length: caller (ASimJPTerrain::PlaceBuildingRegion)
};

class SIMJPTERRAIN_API ASimJPTerrain : public Toshi::TTerrainInterface
{
    TOSHI_DECLARE_CLASS(ASimJPTerrain)

public:
    // UI flag layout in the section flags
    static const unsigned int s_uiNumBitsPerUI;
    static const unsigned int s_uiUIMask;
    static const unsigned int s_uiTLUIShift;
    static const unsigned int s_uiTRUIShift;
    static const unsigned int s_uiBLUIShift;
    static const unsigned int s_uiBRUIShift;
    // UI flag values (what occupies an 8x8 block)
    static const unsigned int s_uiBuilding;
    static const unsigned int s_uiFreeBuilding;
    static const unsigned int s_uiFence;
    static const unsigned int s_uiPaleoTree;
    static const unsigned int s_uiModernTree;
    static const unsigned int s_uiRoad;
    static const unsigned int s_uiWater;
    static const unsigned int s_uiSafariPoint;
    static const unsigned int s_uiDirtyRoad;
    static const unsigned int s_uiRoadWithBench;
    static const unsigned int s_uiDirtyRoadWithBench;
    static const unsigned int s_uiRoadWithBin;
    static const unsigned int s_uiDirtyRoadWithBin;
    static const unsigned int s_uiFreeBuildingHighRectBL;
    static const unsigned int s_uiFreeBuildingHighRectBR;
    static const unsigned int s_uiFreeBuildingHighRectTL;
    static const unsigned int s_uiFreeBuildingHighRectTR;
    static const unsigned int s_uiFreeBuildingHighPlusBL;
    static const unsigned int s_uiFreeBuildingHighPlusBR;
    static const unsigned int s_uiFreeBuildingHighPlusTL;
    static const unsigned int s_uiFreeBuildingHighPlusTR;
    static const unsigned int s_uiPartialObstructedBuilding;
    static const unsigned int s_uiRoad4Mask;
    static const unsigned int s_uiSerialise4Mask;
    // section flags
    static const unsigned int TerrainSectionGrass;
    static const unsigned int TerrainSectionIsActive;
    // UI blocks
    static const unsigned int s_uiTerrainUIBlockSize;
    static const unsigned int s_uiTerrainUIShift;
    static const Toshi::TVector3 s_vSunlight;

    ASimJPTerrain();
    virtual ~ASimJPTerrain();

    virtual void Destroy();                                                                  // slot 3
    virtual float GetShadow(unsigned int x, unsigned int z) const;                           // slot 10
    virtual void ComputeStrataBuffer(Toshi::TStrataFieldBuffer& buffer, unsigned int, unsigned int,
                                     unsigned int, unsigned int);                            // slot 11
    virtual void ComputeShadowBuffer(Toshi::TShadowFieldBuffer& buffer, unsigned int, unsigned int,
                                     unsigned int, unsigned int);                            // slot 12
    virtual unsigned int ComputeGrassMask(Toshi::TTerrainSection* pSection);                 // slot 14
    virtual void Create(unsigned int sizeX, unsigned int sizeZ, Toshi::TRenderInterface* pRenderer,
                        const char* pName);                                                  // slot 16
    virtual void Precache();                                                                 // slot 17

    void GenerateCustom(unsigned int seed, float, float, float, float, int, int, int, int, int, float, float,
                        float);
    void Copy(ASimJPHeightFieldGeneration* pGeneration);
    void GenerateIslaNublar();
    float GetTerrainScore(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const;
    float GetTerrainScore() const;
    float CalcTerrainIntersectDist(const Toshi::TVector3& origin, const Toshi::TVector3& direction, float maxDistance) const;
    bool IsLineObstructed(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float* pSpeed, bool bSkipFirst, bool bSkipLast) const;
    bool IsCoast(unsigned int x, unsigned int z) const;
    void RefreshGrassFlags(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);
    unsigned int GetFlags(unsigned int x, unsigned int z) const;
    void SetFlags(unsigned int x, unsigned int z, unsigned int flags);
    void AddFlags(unsigned int x, unsigned int z, unsigned int flags);
    unsigned int GetUIFlags(unsigned int x, unsigned int z) const;
    void SetUIFlags(unsigned int x, unsigned int z, unsigned int flags);
    bool IsObstructedBuilding(unsigned int x, unsigned int z) const;
    bool IsSafeToPlaceStructure(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const;
    bool IsSafeToLevelCircleRegionUI(unsigned int x, unsigned int z, const Toshi::TVector2& centre, float radiusX,
                                     float radiusZ, float height, float slope) const;
    bool IsSafeToLevelSquareRegionUI(unsigned int x, unsigned int z, const Toshi::TVector2& centre, unsigned int sizeX,
                                     unsigned int sizeZ, float height, float slope) const;
    bool IsSafeToLevelSquareRegion(const Toshi::TVector2& centre, unsigned int sizeX, unsigned int sizeZ, float height,
                                   float slope) const;
    bool IsBuildingInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const;
    bool IsTree(unsigned int x, unsigned int z) const;
    bool IsObstructedInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const;
    bool IsGrass(unsigned int x, unsigned int z) const;
    void PlaceBuildingOverFence(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);
    void PlaceBuildingRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, bool bOverwrite);
    void PlaceBuildingRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                             ATerrainFootprintObstructionData& data);
    void PlaceBuildingRegionFreeHigh(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, int);
    void PlaceTreeRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, bool bPaleoTree);
    bool IsObstructed(unsigned int x, unsigned int z) const;
    void ClearRegionLeaveFence(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);
    void ClearTreesInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);
    bool Deserialise(Toshi::TFile* pFile);
    bool Serialise(Toshi::TFile* pFile);
    bool ClampPositionToTerrain(int& x, int& z) const;
    bool ClampPositionToTerrain(Toshi::TVector2& pos) const;
    bool ClampPositionToTerrain(Toshi::TVector3& pos) const;
    void UnloadTerrainTextures();
    void LoadTerrainTextures();
    void SaveUIDataAsPPM(const Toshi::TCString& fileName);
    void ClearRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);
    void PlaceBuilding(unsigned int x, unsigned int z);
    void PlaceSafariPoint(unsigned int x, unsigned int z);
    void PlaceRoad(unsigned int x, unsigned int z);
    bool IsSafariPoint(unsigned int x, unsigned int z) const;
    bool IsWater(unsigned int x, unsigned int z) const;
    bool IsRoad(unsigned int x, unsigned int z) const;
    bool IsFence(unsigned int x, unsigned int z) const;
    bool IsBuilding(unsigned int x, unsigned int z) const;
    bool IsLand(unsigned int x, unsigned int z) const;

    // UI flag helpers (written here, so they read the flag values from memory)
    static bool __stdcall IsFreeBuildingFlag(unsigned int flags)
    {
        return flags == s_uiFreeBuilding ||
               (flags >= s_uiFreeBuildingHighRectBL && flags <= s_uiFreeBuildingHighPlusTR);
    }
    static bool __stdcall IsBuildingOrFenceFlag(unsigned int flags)
    {
        return flags == s_uiBuilding || flags == s_uiFreeBuilding || flags == s_uiFence ||
               flags >= s_uiFreeBuildingHighRectBL;
    }
    static bool __stdcall IsBuildingFlag(unsigned int flags)
    {
        return flags == s_uiBuilding || flags == s_uiFreeBuilding || flags >= s_uiFreeBuildingHighRectBL;
    }
    // name: guess (IsBuildingInRegion has it inlined after a test for s_uiBuilding)
    static bool __stdcall IsFreeBuildingOrFenceFlag(unsigned int flags)
    {
        return flags == s_uiFreeBuilding || flags == s_uiFence || flags >= s_uiFreeBuildingHighRectBL;
    }
    static unsigned int __stdcall GetBRUIFromFlags(unsigned int flags) { return (flags >> s_uiBRUIShift) & s_uiUIMask; }
    static unsigned int __stdcall GetBLUIFromFlags(unsigned int flags) { return (flags >> s_uiBLUIShift) & s_uiUIMask; }
    static unsigned int __stdcall GetTRUIFromFlags(unsigned int flags) { return (flags >> s_uiTRUIShift) & s_uiUIMask; }
    static unsigned int __stdcall GetTLUIFromFlags(unsigned int flags) { return (flags >> s_uiTLUIShift) & s_uiUIMask; }
    static bool __stdcall IsUIFlagAObstructedBuilding(unsigned int flags)
    {
        return flags == s_uiBuilding || flags == s_uiFence || flags == s_uiPartialObstructedBuilding;
    }
    static bool __stdcall IsUIFlagAPartiallyObstructedBuilding(unsigned int flags)
    {
        return flags == s_uiPartialObstructedBuilding;
    }
    static bool __stdcall IsUIFlagABuilding(unsigned int flags)
    {
        return flags == s_uiBuilding || flags == s_uiFreeBuilding || flags == s_uiFence ||
               flags >= s_uiFreeBuildingHighRectBL;
    }
    static bool __stdcall IsUIFlagATree(unsigned int flags) { return flags == s_uiPaleoTree || flags == s_uiModernTree; }
    static bool __stdcall IsUIFlagRoad(unsigned int flags) { return flags == s_uiRoad; }
    static bool __stdcall IsUIFlagWater(unsigned int flags) { return flags == s_uiWater; }

    void GetLODHeightWithOffset(Toshi::TVector3& pos)
    {
        GetLODHeight(pos);
        ApplyOffsetToPos(pos);
    }
    void GetHeightWithOffset(Toshi::TVector3& pos)
    {
        GetHeight(pos);
        ApplyOffsetToPos(pos);
    }
    void SetKernel(Toshi::TKernelInterface* pKernel) { m_pKernel = pKernel; }
    Toshi::TKernelInterface* GetKernel() { return m_pKernel; }
    bool IsRoadInRegionFast(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const
    {
        return IsInRegionFast(x0, z0, x1, z1, s_uiRoad4Mask, s_uiRoad);
    }
    bool IsRoadInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const
    {
        return IsInRegion(x0, z0, x1, z1, s_uiRoad);
    }
    APerlinNoise& GetNoiseTexture() { return m_oNoiseTexture; }
    // centre of a UI block, in height field units
    void ConvertUISquareCoordsToPos(unsigned char uiX, unsigned char uiZ, int& x, int& z) const
    {
        unsigned int halfBlock = s_uiTerrainUIBlockSize / 2;
        unsigned int centreX = halfBlock + uiX * 8;
        unsigned int centreZ = halfBlock + uiZ * 8;
        x = centreX;
        z = centreZ;
    }
    void ConvertPosToUISquareCoords(int x, int z, unsigned char& uiX, unsigned char& uiZ) const
    {
        unsigned int squareX = static_cast<unsigned int>(x) / 8;
        unsigned int squareZ = static_cast<unsigned int>(z) / 8;
        uiX = squareX;
        uiZ = squareZ;
    }
    bool IsPositionValid(unsigned int x, unsigned int z) const
    {
        unsigned int sectionX = x / 16;
        unsigned int sectionZ = z / 16;
        return sectionX < GetHeightField()->GetFieldSectionsX() && sectionZ < GetHeightField()->GetFieldSectionsZ();
    }
    int GetFieldUIBlocksZ() { return GetHeightField()->GetFieldSizeZ() >> s_uiTerrainUIShift; }
    int GetFieldUIBlocksX() { return GetHeightField()->GetFieldSizeX() >> s_uiTerrainUIShift; }

private:
    virtual void ComputeAuxBuffer(unsigned int x, unsigned int z);                           // slot 13

    bool IsEdgeOfMountain(float height, float mountainHeight, float range)
    {
        return height > mountainHeight - range && height < mountainHeight + range;
    }
    bool IsSteep(float slope, float maxSlope) { return slope > maxSlope; }
    bool IsMountainHeight(float height, float mountainHeight) { return height >= mountainHeight; }
    bool IsHillsHeight(float height, float hillsHeight, float mountainHeight)
    {
        return height >= hillsHeight && height <= mountainHeight + 0.1f;
    }
    bool IsEdgeOfHills(float height, float hillsHeight, float range)
    {
        return height > hillsHeight - range && height < hillsHeight + range;
    }
    bool IsOnLand(float height) { return height > 0.0f; }
    bool IsUnderWater(float height) { return height < 0.0f; }
    bool IsBetweenDeepWaterAndHills(float height) { return height > m_fDeepWaterHeight && height < m_fHillsHeight; }
    bool IsCloseToWater(float height) { return height > -1.0f && height <= 1.0f; }

    void PlaceRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, unsigned int uiFlags,
                     bool bMarkDirty);
    bool IsInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, unsigned int flags) const;
    bool IsInRegionFast(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, unsigned int mask,
                        unsigned int flags) const;
    void InitializeGrass();
    void InitializeUIFlags();
    float ComputeStrataPoint(unsigned int x, unsigned int z);
    void ApplyOffsetToPos(Toshi::TVector3& pos);

protected:
    // ASimJPPrevTerrain's constructor sets its own values
    /* 0x508 */ APerlinNoise m_oNoise;
    /* 0x5B8 */ APerlinNoise m_oNoiseTexture;
    // terrain generation and strata settings, set by the constructor (names invented where marked)
    /* 0x668 */ float m_fDeepWaterHeight;       // -3.0 (name invented)
    /* 0x66C */ float m_unk66C;                 // 1.0
    /* 0x670 */ float m_unk670;                 // 6.0
    /* 0x674 */ float m_fHillsHeight;           // 0.3 (name invented)
    /* 0x678 */ float m_unk678;                 // 0.3
    /* 0x67C */ float m_unk67C;                 // 5.0
    /* 0x680 */ float m_unk680;                 // 21.18
    /* 0x684 */ float m_unk684;
    /* 0x688 */ float m_unk688;                 // 0.05 / 255
    /* 0x68C */ float m_unk68C;
    /* 0x690 */ float m_unk690;                 // 0.1
    /* 0x694 */ float m_unk694;                 // 0.25
    /* 0x698 */ float m_unk698;                 // 0.46 / 255
    /* 0x69C */ float m_unk69C;                 // 0.12
    /* 0x6A0 */ float m_unk6A0;                 // 0.15
    /* 0x6A4 */ float m_unk6A4;                 // 0.32
    /* 0x6A8 */ float m_unk6A8;                 // 0.4 / 255
    /* 0x6AC */ float m_unk6AC;                 // 0.7
    /* 0x6B0 */ float m_unk6B0;                 // 0.8
    /* 0x6B4 */ float m_unk6B4;                 // 3.6
    /* 0x6B8 */ float m_unk6B8;                 // 0.2
    /* 0x6BC */ int m_unk6BC;                   // 1234
    /* 0x6C0 */ float m_unk6C0;
    /* 0x6C4 */ float m_unk6C4;                 // 0.1
    /* 0x6C8 */ float m_unk6C8;
    /* 0x6CC */ Toshi::TKernelInterface* m_pKernel;
};

#endif
