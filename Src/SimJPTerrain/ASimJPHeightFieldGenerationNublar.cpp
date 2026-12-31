// ASimJPHeightFieldGeneration: the island of the game's own missions, from two pictures and three rivers.
#include <math.h>
#include "ASimJPHeightField.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPRiverGeneration.h"
#include "APerlinNoise.h"
#include "TCString.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"
#include "TVector.h"

extern APerlinNoise g_10024420;

// Takes the time since the last call; CreateIslaNublar does it around each of its steps and nothing uses the result.
// name: guess
static inline void MeasureStep(Toshi::THPTimer& timer)
{
    timer.Update();
    timer.GetCurrent();
}

void ASimJPHeightFieldGeneration::CreateIslaNublar()
{
    m_unk10 = 0x3AD81337;
    g_10024420.init(m_unk10);
    m_oRand.SetSeed(m_unk10);
    int width = m_sWidth;
    int height = m_sHeight;

    Toshi::THPTimer timer;
    MeasureStep(timer);
    EnableScratchPad();
    Toshi::TCString fileName("Data\\nu_shhm.ppm");
    if (!LoadPPM(fileName, false))
    {
        SetAllZero();
        return;
    }
    SwapBuffers();
    fileName = "Data\\nu_shsp.ppm";
    if (!LoadPPM(fileName, false))
    {
        SetAllZero();
        return;
    }
    SwapBuffers();
    MeasureStep(timer);

    // three rivers, which spring from the same place
    MeasureStep(timer);
    Toshi::TVector2* starts = new Toshi::TVector2[3];
    Toshi::TVector2* ends = new Toshi::TVector2[3];
    float* widths = new float[3];
    starts[0].Set(580.0f, 55.0f);
    ends[0].Set(465.0f, 456.0f);
    starts[1].Set(465.0f, 456.0f);
    ends[1].Set(720.0f, 535.0f);
    starts[2].Set(465.0f, 456.0f);
    ends[2].Set(680.0f, 763.0f);
    widths[0] = 64.0f;
    widths[1] = 48.0f;
    widths[2] = 80.0f;
    ASimJPRiverGeneration** rivers = new ASimJPRiverGeneration*[3];
    int i;
    for (i = 0; i < 3; i++)
    {
        int startX = (int)starts[i].x;
        int startY = (int)starts[i].y;
        int endX = (int)ends[i].x;
        int endY = (int)ends[i].y;
        // a longer river gets more points
        float detail = (float)sqrt((endX - startX) * (endX - startX) + (endY - startY) * (endY - startY)) / width * 0.8f + 0.2f;
        rivers[i] = new ASimJPRiverGeneration((int)(detail * 80.0f), detail * 80.0f, (float)startX, (float)startY, (float)endX, (float)endY,
                                              0.0f, 0.0f, (float)(width - 1), (float)(height - 1));
        ConvertToHeightField(rivers[i], true, 1.0f, 1.0f);
    }
    MeasureStep(timer);

    MeasureStep(timer);
    AddHills(m_sWidth, m_sHeight, ASimJPHeightField::sm_fDefaultHillHeight, ASimJPHeightField::sm_fDefaultBeachHeight,
             ASimJPHeightField::sm_fDefaultFalloff, starts, ends, 3);
    MeasureStep(timer);

    MeasureStep(timer);
    TranslateHeight(-ASimJPHeightField::sm_fDefaultWaterHeight);
    MeasureStep(timer);

    MeasureStep(timer);
    AddDeepOcean(m_sWidth, m_sHeight, -ASimJPHeightField::sm_fDefaultWaterHeight);
    MeasureStep(timer);

    MeasureStep(timer);
    Average(3);
    MeasureStep(timer);

    delete[] starts;
    delete[] ends;
    delete[] widths;
    for (i = 0; i < 3; i++)
    {
        delete rivers[i];
    }
    delete[] rivers;

    // the pictures are upside down
    for (int x = 0; x < m_sWidth; x++)
    {
        for (int y = 0; y < m_sHeight >> 1; y++)
        {
            float value = m_ppData[x][y];
            m_ppData[x][y] = m_ppData[x][m_sHeight - y - 1];
            m_ppData[x][m_sHeight - y - 1] = value;
        }
    }
}
