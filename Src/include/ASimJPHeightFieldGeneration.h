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

// The enumerator values are not known yet
enum ASimJPHeightFieldGenerationThickenType { };
enum ASimJPHeightFieldGenerationPosEnum { };
enum ASimJPHeightFieldGenerationOperEnum { };

class SIMJPTERRAIN_API ASimJPHeightFieldGeneration
{
public:
    enum GENERATION_ISLAND_SHAPE
    {
        GENERATION_ISLAND_SHAPE_0,
        GENERATION_ISLAND_SHAPE_1
    };

    static Toshi::TRandom m_oRand;

    ASimJPHeightFieldGeneration();
    ASimJPHeightFieldGeneration(int width, int height);
    virtual ~ASimJPHeightFieldGeneration();

    void EnableScratchPad();
    float GetMagnitude();
    void SaveAsFullQuality(const Toshi::TCString& fileName);
    void SaveAsPPM(const Toshi::TCString& fileName, bool normalise, bool coloured);
    void GetInlandMountainPos(float& position, float unused, int blurSize);
    void SaveAsErrorPPM(const Toshi::TCString& fileName, unsigned int sectionX, unsigned int sectionY, unsigned int x, unsigned int y, bool normalise);
    bool LoadFullQuality(const Toshi::TCString& fileName);
    bool LoadPPM(const Toshi::TCString& fileName, bool resize);
    void CreateIslaNublar();
    void CreatePreviewIsland(unsigned int width, unsigned int height, unsigned int seed, float, float, float, float, int, int, int, int, int, float, float, float);
    void CreateEntireIsland(unsigned int seed, float, float, float, float, int, int, int, int, int, float, float, float);
    bool IsBuildableArea(unsigned int x, unsigned int y);
    ASimJPHeightFieldGeneration* Copy();
    ASimJPHeightFieldGeneration* CopyRegion(int x0, int y0, int x1, int y1);
    void HeightBasedSmooth(int size, float threshold);
    void SquareSmooth(int x0, int y0, int x1, int y1, int size);
    void CreateCircle(unsigned int width, unsigned int height, bool fill);
    void Thicken(float, int, ASimJPHeightFieldGenerationThickenType, int);
    void Add(ASimJPHeightFieldGeneration* other, ASimJPHeightFieldGenerationPosEnum position,
             ASimJPHeightFieldGenerationOperEnum operation, float strength, int startX, int startY, bool onlyLand);
    void Average(int);
    void AverageWithoutEdgeCase(int);
    void AverageSubPixel(float size);
    bool FastDiamondSquare(unsigned short top, unsigned short bottom, unsigned short left, unsigned short right, unsigned short level);
    void AverageCircleRegion(int centreX, int centreY, int radiusX, int radiusY, int size);
    bool DoesMountainFit(unsigned int width, unsigned int height, const Toshi::TVector2* positions, float* radii, int count, int index, float offsetX, float offsetY);
    float AveragePoint(int x, int y, int);
    void AddHills(unsigned int width, unsigned int height, float hillHeight, float beachHeight, float falloff, Toshi::TVector2* starts,
                  Toshi::TVector2* ends, unsigned int count);
    void CreateIslandShape(unsigned int width, unsigned int height, float power, GENERATION_ISLAND_SHAPE shape);
    bool GetNewRiverPositions(unsigned int width, unsigned int height, Toshi::TVector2& start, Toshi::TVector2& end, bool fixedStart);
    void CreateRivers(unsigned int width, unsigned int height, Toshi::TVector2* starts, Toshi::TVector2* ends, int noOfRivers, int noOfJoins);
    void CalcMountainInfo(unsigned int width, unsigned int height, Toshi::TVector2* positions, float*& radii, int count, int maxRadius,
                          float minPercentBuildable, float maxPercentBuildable);
    void CreateMountain(int noOfOctaves, int x, int y, int size, float height, float, bool, bool);
    void AddDeepOcean(unsigned int width, unsigned int height, float depth);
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
#ifdef ASIMJPHEIGHTFIELDGENERATION_CHECK_NOT_INLINED       // CreateEntireIsland calls it out of line
    void CheckAllSections();
#else
    void CheckAllSections() {}
#endif
    void SetScratchData(int x, int y, float value) { m_ppScratchData[x][y] = value; }
#ifdef ASIMJPHEIGHTFIELDGENERATION_SETDATA_NOT_INLINED      // ASimJPRiverGeneration::ConvertToHeightField calls it out of line
    void SetData(int x, int y, float value);
#else
    void SetData(int x, int y, float value) { m_ppData[x][y] = value; }
#endif
#ifdef ASIMJPHEIGHTFIELDGENERATION_ACCESSORS_NOT_INLINED     // ASimJPHeightField::CopyHeightField calls them out of line
    int GetHeight();
    int GetWidth();
#else
    int GetHeight() { return m_sHeight; }
    int GetWidth() { return m_sWidth; }
#endif
    float GetScratchData(int x, int y) { return m_ppScratchData[x][y]; }
#ifdef ASIMJPHEIGHTFIELDGENERATION_ACCESSORS_NOT_INLINED
    float GetData(int x, int y);
#else
    float GetData(int x, int y) { return m_ppData[x][y]; }
#endif
#ifdef ASIMJPHEIGHTFIELDGENERATION_SWAPBUFFERS_NOT_INLINED      // ASimJPHeightField::CreateMountain calls it out of line
    void SwapBuffers();
#else
    void SwapBuffers()
    {
        float** ppData = m_ppData;
        m_ppData = m_ppScratchData;
        m_ppScratchData = ppData;
    }
#endif
    void SetKernel(Toshi::TKernelInterface* pKernel) { m_pKernel = pKernel; }
    Toshi::TKernelInterface* GetKernel() { return m_pKernel; }

private:
    friend class ASimJPHeightField;         // CopyHeightField reads the grid itself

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
