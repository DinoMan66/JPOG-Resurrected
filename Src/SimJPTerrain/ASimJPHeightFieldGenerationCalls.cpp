// ASimJPHeightFieldGeneration: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightFieldGeneration.h"
#include "TNewDelete.h"
#include "TMath.h"
#include <math.h>
#include "ASimJPHeightField.h"

// a new height field holding the points x0..x1, y0..y1 (inclusive), clipped to this one
ASimJPHeightFieldGeneration* ASimJPHeightFieldGeneration::CopyRegion(int x0, int y0, int x1, int y1)
{
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= m_sWidth)
        x1 = m_sWidth - 1;
    if (y1 >= m_sHeight)
        y1 = m_sHeight - 1;

    int width = x1 - x0 + 1;
    int height = y1 - y0 + 1;
    ASimJPHeightFieldGeneration* pCopy = new ASimJPHeightFieldGeneration(width, height);

    for (int x = x0; x <= x1; x++)
        for (int y = y0; y <= y1; y++)
            pCopy->m_ppData[x - x0][y - y0] = m_ppData[x][y];

    return pCopy;
}

void ASimJPHeightField::GenerateCustomHeightField(unsigned int seed, float arg1, float arg2, float arg3, float arg4, int arg5, int arg6,
                                                  int arg7, int arg8, int arg9, float arg10, float arg11, float arg12)
{
    ASimJPHeightFieldGeneration generation(GetFieldSizeX(), GetFieldSizeZ());
    generation.SetKernel(m_pKernel);
    generation.EnableScratchPad();
    generation.CreateEntireIsland(seed, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    CopyHeightField(generation);
}
