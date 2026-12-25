// ASimJPHeightField (SimJPTerrain.dll, Z:\Projects\SimJP\Source\World\ASimJPHeightField.cpp): the
// park's THeightField. Builds the island (GenerateIslaNublar / GenerateCustomHeightField copy an
// ASimJPHeightFieldGeneration into it) and reshapes it in play (levelling, mountains, paths).
// 0x6B4 bytes (CreateObject).
#ifndef ASIMJPHEIGHTFIELD_H
#define ASIMJPHEIGHTFIELD_H
#include "SimJPTerrainAPI.h"
#include "TTerrainInterface.h"
#include "APerlinNoise.h"

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi {
class TKernelInterface;
}
class ASimJPHeightFieldGeneration;

class SIMJPTERRAIN_API ASimJPHeightField : public Toshi::THeightField
{
    TOSHI_DECLARE_CLASS(ASimJPHeightField)

public:
    enum TERRAIN_TYPE { };
    enum eTerrainDirEnum { };

    enum
    {
        BLEND_ROWS = 150                    // entries in each blend table (0x12C bytes)
    };

    static unsigned int sm_uiDefaultSeed;
    static float sm_fDefaultBeachHeight;
    static float sm_fDefaultFalloff;
    static float sm_fDefaultIslandShapePower;
    static float sm_fDefaultHillHeight;
    static int sm_iDefaultNoOfMountains;
    static int sm_iDefaultMaxMountainRadius;
    static int sm_iDefaultMaxMountainHeight;
    static int sm_iDefaultNoOfRivers;
    static int sm_iDefaultNoOfRiverJoins;
    static float sm_fDefaultMinPercentBuildableLand;
    static float sm_fDefaultMaxPercentBuildableLand;
    static float sm_fDefaultWaterHeight;
    static float sm_fDeformNoiseMag;
    static const float sm_fMaxHeight;
    static const float sm_fMinHeight;
    static const float sm_fDefaultDeformRatio;

    ASimJPHeightField();
    virtual ~ASimJPHeightField();

    void GenerateIslaNublar();
    void GenerateCustomHeightField(unsigned int seed, float, float, float, float, int, int, int, int, int,
                                   float, float, float);
    void Copy(ASimJPHeightFieldGeneration* pGeneration);

    void SetKernel(Toshi::TKernelInterface* pKernel) { m_pKernel = pKernel; }
    Toshi::TKernelInterface* GetKernel() { return m_pKernel; }
    unsigned short GetBlendZEnd(unsigned int z) { return m_ausBlendZEnd[z - m_uiBlendOriginZ]; }
    unsigned short GetBlendZStart(unsigned int z) { return m_ausBlendZStart[z - m_uiBlendOriginZ]; }
    unsigned short GetBlendXEnd(unsigned int x) { return m_ausBlendXEnd[x - m_uiBlendOriginX]; }
    unsigned short GetBlendXStart(unsigned int x) { return m_ausBlendXStart[x - m_uiBlendOriginX]; }
    int GetDeformMaxZ() { return m_iDeformMaxZ; }
    int GetDeformMinZ() { return m_iDeformMinZ; }
    int GetDeformMaxX() { return m_iDeformMaxX; }
    int GetDeformMinX() { return m_iDeformMinX; }

private:
    void CopyHeightField(ASimJPHeightFieldGeneration& generation);
    void LockMultipleBuffers();
    void UnLockMultipleBuffers();
    void GetMaxAndMinHeight(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float& maximum, float& minimum);

    /* 0x40 */ unsigned char m_unk40[0x04];
    /* 0x44 */ int m_unk44;                 // -1 while the buffers are locked
    /* 0x48 */ int m_unk48;
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ int m_unk50;
    /* 0x54 */ unsigned char m_unk54[0xD0];
    /* 0x124 */ int m_unk124;
    /* 0x128 */ unsigned char m_unk128[0x08];
    /* 0x130 */ APerlinNoise m_oDeformNoise;    // (name invented)
    /* 0x1E0 */ int m_iDeformMinX;              // area changed while the buffers are locked
    /* 0x1E4 */ int m_iDeformMinZ;
    /* 0x1E8 */ int m_iDeformMaxX;
    /* 0x1EC */ int m_iDeformMaxZ;
    /* 0x1F0 */ Toshi::TKernelInterface* m_pKernel;
    /* 0x1F4 */ unsigned int m_uiBlendOriginZ;  // first row of the blend tables (name invented)
    /* 0x1F8 */ unsigned int m_uiBlendOriginX;
    /* 0x1FC */ int m_unk1FC;
    /* 0x200 */ int m_unk200;
    /* 0x204 */ unsigned short m_ausBlendXStart[BLEND_ROWS];
    /* 0x330 */ unsigned short m_ausBlendZStart[BLEND_ROWS];
    /* 0x45C */ unsigned short m_ausBlendXEnd[BLEND_ROWS];
    /* 0x588 */ unsigned short m_ausBlendZEnd[BLEND_ROWS];
};

#endif
