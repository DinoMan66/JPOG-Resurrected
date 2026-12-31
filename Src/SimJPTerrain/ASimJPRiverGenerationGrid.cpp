// ASimJPRiverGeneration: draws the river into a grid.
#define SIMJPTERRAIN_EXPORTS
#define ASIMJPHEIGHTFIELDGENERATION_SETDATA_NOT_INLINED
#include "TNewDelete.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPRiverGeneration.h"

// Each segment is drawn as a line of 1.0
ASimJPHeightFieldGeneration* ASimJPRiverGeneration::ConvertToHeightField(int width, int height, bool thin)
{
    ASimJPHeightFieldGeneration* grid = new ASimJPHeightFieldGeneration(width, height);
    grid->SetAllZero();
    for (int i = 0; i < m_iNoOfPoints - 1; i++)
    {
        float x0 = m_pPoints[i].x;
        float y0 = m_pPoints[i].y;
        float x1 = m_pPoints[i + 1].x;
        float y1 = m_pPoints[i + 1].y;
        if (x0 < 0.0f)
        {
            x0 = 0.0f;
        }
        if (y0 < 0.0f)
        {
            y0 = 0.0f;
        }
        if (x1 < 0.0f)
        {
            x1 = 0.0f;
        }
        if (y1 < 0.0f)
        {
            y1 = 0.0f;
        }
        if (x0 >= width)
        {
            x0 = width - 1;
        }
        if (y0 >= height)
        {
            y0 = height - 1;
        }
        if (x1 >= width)
        {
            x1 = width - 1;
        }
        if (y1 >= height)
        {
            y1 = height - 1;
        }
        float lengthX = x1 - x0;
        float lengthY = y1 - y0;
        if (lengthX < 0.0f)
        {
            lengthX = -lengthX;
        }
        if (lengthY < 0.0f)
        {
            lengthY = -lengthY;
        }
        float step = lengthX > lengthY ? 1.0f / lengthX : 1.0f / lengthY;
        if (step > 1.0f)
        {
            step = 1.0f;
        }
        float t = 0.0f;
        do
        {
            float rest = 1.0f - t;
            grid->SetData((int)(x0 * rest + x1 * t), (int)(y0 * rest + y1 * t), 1.0f);
            t += step;
        } while (t <= 1.0f);
    }
    if (thin != true)
    {
        grid->Thicken(0.9f, 5, (ASimJPHeightFieldGenerationThickenType)1, 0);
    }
    return grid;
}
