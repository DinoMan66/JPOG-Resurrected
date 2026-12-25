// ASimJPHeightFieldGeneration (SimJPTerrain.dll, Z:\Projects\SimJP\Source\world\
// ASimJPHeightFieldGeneration.cpp): a working grid of float heights used to build an island
// (diamond-square, rivers, hills, mountains, smoothing) before it is copied into the height field.
// The grid is an array of m_sWidth columns, each m_sHeight floats: GetData(x, y) = m_ppData[x][y].
// 0x28 bytes; the copy constructor and operator= are compiler-generated.
#ifndef ASIMJPHEIGHTFIELDGENERATION_H
#define ASIMJPHEIGHTFIELDGENERATION_H
#include "SimJPTerrainAPI.h"
#include "TRandom.h"

namespace Toshi {
class TKernelInterface;
class TCString;
class TVector2;
}
class ASimJPRiverGeneration;
class ASimJPTendrilsGeneration;

class SIMJPTERRAIN_API ASimJPHeightFieldGeneration
{
public:
    static Toshi::TRandom m_oRand;

    ASimJPHeightFieldGeneration();
    ASimJPHeightFieldGeneration(int width, int height);
    virtual ~ASimJPHeightFieldGeneration();

    void EnableScratchPad();
    float GetMagnitude();
    void SaveAsFullQuality(const Toshi::TCString& fileName);
    bool LoadFullQuality(const Toshi::TCString& fileName);
    bool LoadPPM(const Toshi::TCString& fileName, bool);
    void CreateIslaNublar();
    void CreateEntireIsland(unsigned int seed, float, float, float, float, int, int, int, int, int, float, float, float);
    bool IsBuildableArea(unsigned int x, unsigned int y);
    ASimJPHeightFieldGeneration* Copy();
    ASimJPHeightFieldGeneration* CopyRegion(int x0, int y0, int x1, int y1);
    void HeightBasedSmooth(int size, float threshold);
    void SquareSmooth(int, int, int, int, int);
    void Average(int);
    void AverageWithoutEdgeCase(int);
    float AveragePoint(int x, int y, int);
    void TranslateHeight(float offset);
    void SetAllZero();
    void ScaleAndTranslate(float scale, float offset);
    void Scale(float scale);
    void SobelDualEdgeMask(float* pSource);
    void SetEdgesZero(int border, int power);
    void Normalize();
    void Invert();
    void ChopNegative();
    void ChopAboveOne();
    void LowerDepthResolution(int);
    void FlipXY();
    void ConvertToHeightField(ASimJPRiverGeneration* pRiver, bool, float, float);
    void ConvertToHeightField(ASimJPTendrilsGeneration* pTendrils, int, int, int, int, bool, float, float);
    float CalcPercentageLand(float);
    void EmphasizeCenter(float);

    bool CheckHeight(float, float, unsigned int, unsigned int, unsigned int, unsigned int) { return true; }
    void CheckSection(unsigned int, unsigned int) {}
    void CheckAllSections() {}
    void SetScratchData(int x, int y, float value) { m_ppScratchData[x][y] = value; }
    void SetData(int x, int y, float value) { m_ppData[x][y] = value; }
    int GetHeight() { return m_sHeight; }
    int GetWidth() { return m_sWidth; }
    float GetScratchData(int x, int y) { return m_ppScratchData[x][y]; }
    float GetData(int x, int y) { return m_ppData[x][y]; }
    void SwapBuffers()
    {
        float** ppData = m_ppData;
        m_ppData = m_ppScratchData;
        m_ppScratchData = ppData;
    }
    void SetKernel(Toshi::TKernelInterface* pKernel) { m_pKernel = pKernel; }
    Toshi::TKernelInterface* GetKernel() { return m_pKernel; }

private:
    /* 0x04 */ float** m_ppData;
    /* 0x08 */ short m_sWidth;
    /* 0x0A */ short m_sHeight;
    /* 0x0C */ int m_iSize;                 // width * height
    /* 0x10 */ int m_unk10;
    /* 0x14 */ float** m_ppScratchData;     // second grid, see EnableScratchPad / SwapBuffers
    /* 0x18 */ float m_unk18;               // 10.0
    /* 0x1C */ bool m_unk1C;
    /* 0x20 */ float m_unk20;               // 0.2
    /* 0x24 */ Toshi::TKernelInterface* m_pKernel;
};

#endif
