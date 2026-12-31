// ASimJPHeightFieldGeneration: a random island, step by step.
#define ASIMJPHEIGHTFIELDGENERATION_CHECK_NOT_INLINED
#include "ASimJPHeightFieldGeneration.h"
#include "APerlinNoise.h"
#include "TCString.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"
#include "TVector.h"

extern APerlinNoise g_10024420;

// Takes the time since the last call; CreateEntireIsland does it around each of its steps and nothing uses the result.
// name: guess
static inline void MeasureStep(Toshi::THPTimer& timer)
{
    timer.Update();
    timer.GetCurrent();
}

// The parameters are those of ASimJPHeightField's sm_fDefault... and sm_iDefault... members, in their order.
void ASimJPHeightFieldGeneration::CreateEntireIsland(unsigned int seed, float beachHeight, float falloff, float islandShapePower,
                                                     float hillHeight, int noOfMountains, int maxMountainRadius, int maxMountainHeight,
                                                     int noOfRivers, int noOfRiverJoins, float minPercentBuildableLand,
                                                     float maxPercentBuildableLand, float waterHeight)
{
    m_unk10 = seed;
    g_10024420.init(m_unk10);
    m_oRand.SetSeed(m_unk10);

    Toshi::THPTimer timer;
    Toshi::TCString fileName;           // the original constructs it here and never uses it
    MeasureStep(timer);
    GENERATION_ISLAND_SHAPE shape = GENERATION_ISLAND_SHAPE_1;
    if (m_oRand.GetInt(2) == 0)
    {
        shape = GENERATION_ISLAND_SHAPE_0;
    }
    CreateIslandShape(m_sWidth, m_sHeight, islandShapePower, shape);
    MeasureStep(timer);
    CheckAllSections();

    MeasureStep(timer);
    Toshi::TVector2* starts = new Toshi::TVector2[noOfRivers];
    Toshi::TVector2* ends = new Toshi::TVector2[noOfRivers];
    if (noOfRivers > 0)
    {
        CreateRivers(m_sWidth, m_sHeight, starts, ends, noOfRivers, noOfRiverJoins);
    }
    MeasureStep(timer);
    CheckAllSections();

    float* radii = 0;
    Toshi::TVector2* positions = 0;
    MeasureStep(timer);
    if (noOfMountains > 0)
    {
        radii = new float[noOfMountains];
        positions = new Toshi::TVector2[noOfMountains];
        for (int i = 0; i < noOfMountains; i++)
        {
            positions[i].x = 0.0f;
            positions[i].y = 0.0f;
        }
        CalcMountainInfo(m_sWidth, m_sHeight, positions, radii, noOfMountains, maxMountainRadius, minPercentBuildableLand,
                         maxPercentBuildableLand);
    }
    MeasureStep(timer);

    MeasureStep(timer);
    AddHills(m_sWidth, m_sHeight, hillHeight, beachHeight, falloff, starts, ends, noOfRivers);
    CheckAllSections();
    delete[] starts;
    delete[] ends;
    MeasureStep(timer);

    MeasureStep(timer);
    float offset = -waterHeight;
    TranslateHeight(offset);
    MeasureStep(timer);
    CheckAllSections();

    MeasureStep(timer);
    if (noOfMountains > 0)
    {
        for (int mountain = 0; mountain < noOfMountains; mountain++)
        {
            float radius = radii[mountain];
            CreateMountain(4, (int)(positions[mountain].x - radius), (int)(positions[mountain].y - radius), (int)(radius * 2.0f),
                           (float)maxMountainHeight / (float)maxMountainRadius, 1.0f, true, true);
        }
        delete[] positions;
        delete[] radii;
    }
    CheckAllSections();
    MeasureStep(timer);

    MeasureStep(timer);
    AddDeepOcean(m_sWidth, m_sHeight, offset);
    CheckAllSections();
    MeasureStep(timer);

    // The smoothing leaves the points at the edge out; they come from the grid it has read.
    MeasureStep(timer);
    AverageWithoutEdgeCase(3);
    int x;
    int y;
    for (y = 0; y < m_sHeight; y++)
    {
        m_ppData[0][y] = m_ppScratchData[0][y];
    }
    for (y = 0; y < m_sHeight; y++)
    {
        m_ppData[m_sWidth - 1][y] = m_ppScratchData[m_sWidth - 1][y];
    }
    for (x = 0; x < m_sWidth; x++)
    {
        m_ppData[x][0] = m_ppScratchData[x][0];
    }
    for (x = 0; x < m_sWidth; x++)
    {
        m_ppData[x][m_sHeight - 1] = m_ppScratchData[x][m_sHeight - 1];
    }
    CheckAllSections();
    MeasureStep(timer);
}

// A small picture of the island that CreateEntireIsland would build from the same numbers. width and height are the size of the
// real island: positions and sizes are worked out for it and then scaled down to this grid. The last smoothing is left out.
void ASimJPHeightFieldGeneration::CreatePreviewIsland(unsigned int width, unsigned int height, unsigned int seed, float beachHeight,
                                                      float falloff, float islandShapePower, float hillHeight, int noOfMountains,
                                                      int maxMountainRadius, int maxMountainHeight, int noOfRivers, int noOfRiverJoins,
                                                      float minPercentBuildableLand, float maxPercentBuildableLand, float waterHeight)
{
    m_unk10 = seed;
    g_10024420.init(m_unk10);
    m_oRand.SetSeed(m_unk10);

    Toshi::THPTimer timer;
    MeasureStep(timer);
    GENERATION_ISLAND_SHAPE shape = GENERATION_ISLAND_SHAPE_1;
    if (m_oRand.GetInt(2) == 0)
    {
        shape = GENERATION_ISLAND_SHAPE_0;
    }
    CreateIslandShape(width, height, islandShapePower, shape);
    SetEdgesZero(2, 4);
    timer.Update();

    MeasureStep(timer);
    Toshi::TVector2* starts = new Toshi::TVector2[noOfRivers];
    Toshi::TVector2* ends = new Toshi::TVector2[noOfRivers];
    if (noOfRivers > 0)
    {
        CreateRivers(width, height, starts, ends, noOfRivers, noOfRiverJoins);
    }
    timer.Update();

    float* radii = 0;
    Toshi::TVector2* positions = 0;
    MeasureStep(timer);
    if (noOfMountains > 0)
    {
        radii = new float[noOfMountains];
        positions = new Toshi::TVector2[noOfMountains];
        for (int i = 0; i < noOfMountains; i++)
        {
            positions[i].x = 0.0f;
            positions[i].y = 0.0f;
        }
        CalcMountainInfo(width, height, positions, radii, noOfMountains, maxMountainRadius, minPercentBuildableLand,
                         maxPercentBuildableLand);
    }
    MeasureStep(timer);

    float scaleX = m_sWidth / (float)width;
    float scaleY = m_sHeight / (float)height;
    float scale = (scaleY + scaleX) * 0.5f;
    for (int river = 0; river < noOfRivers; river++)
    {
        starts[river].x *= scaleX;
        starts[river].y *= scaleY;
        ends[river].x *= scaleX;
        ends[river].y *= scaleY;
    }
    AddHills(width, height, hillHeight, beachHeight, falloff, starts, ends, noOfRivers);
    delete[] starts;
    delete[] ends;
    timer.Update();

    MeasureStep(timer);
    float offset = -waterHeight;
    TranslateHeight(offset);
    timer.Update();

    MeasureStep(timer);
    if (noOfMountains > 0)
    {
        for (int mountain = 0; mountain < noOfMountains; mountain++)
        {
            float radius = radii[mountain];
            CreateMountain(4, (int)((positions[mountain].x - radius) * scaleX), (int)((positions[mountain].y - radius) * scaleY),
                           (int)(radius * 2.0f * scale), maxMountainHeight * scale / (scale * maxMountainRadius), 0.7f / scale, false,
                           true);
        }
        delete[] positions;
        delete[] radii;
    }
    timer.Update();

    MeasureStep(timer);
    AddDeepOcean(width, height, offset);
    timer.Update();

    MeasureStep(timer);
    timer.Update();
}
