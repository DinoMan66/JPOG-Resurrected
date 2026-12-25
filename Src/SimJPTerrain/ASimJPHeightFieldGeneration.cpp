// Z:\Projects\SimJP\Source\world\ASimJPHeightFieldGeneration.cpp - the working height grid used
// to generate an island.
// Not written yet: the generation steps (diamond-square, rivers, hills, mountains, smoothing),
// file I/O (PPM, full quality), CopyRegion.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightFieldGeneration.h"
#include "TNewDelete.h"
#include "TMath.h"
#include <math.h>

Toshi::TRandom ASimJPHeightFieldGeneration::m_oRand;

ASimJPHeightFieldGeneration::ASimJPHeightFieldGeneration(int width, int height)
{
    m_ppScratchData = 0;
    m_unk18 = 10.0f;
    m_unk1C = false;
    m_unk20 = 0.2f;
    m_pKernel = 0;
    m_sWidth = width;
    m_sHeight = height;
    m_iSize = width * height;

    m_ppData = new float*[width];
    for (int x = 0; x < m_sWidth; x++)
        m_ppData[x] = new float[height];
}

ASimJPHeightFieldGeneration::ASimJPHeightFieldGeneration()
{
    m_ppScratchData = 0;
    m_unk18 = 10.0f;
    m_unk1C = false;
    m_unk20 = 0.2f;
    m_pKernel = 0;
    m_sWidth = 0;
    m_sHeight = 0;
    m_iSize = 0;
}

ASimJPHeightFieldGeneration::~ASimJPHeightFieldGeneration()
{
    int x;

    if (m_ppData)
    {
        for (x = 0; x < m_sWidth; x++)
            delete[] m_ppData[x];
        delete[] m_ppData;
    }
    if (m_ppScratchData)
    {
        for (x = 0; x < m_sWidth; x++)
            delete[] m_ppScratchData[x];
        delete[] m_ppScratchData;
    }
}

// allocates the second grid (SetScratchData / SwapBuffers) the first time it is needed
void ASimJPHeightFieldGeneration::EnableScratchPad()
{
    if (m_ppScratchData)
        return;

    m_ppScratchData = new float*[m_sWidth];
    for (int x = 0; x < m_sWidth; x++)
        m_ppScratchData[x] = new float[m_sHeight];
}

void ASimJPHeightFieldGeneration::TranslateHeight(float offset)
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            m_ppData[x][y] += offset;
}

void ASimJPHeightFieldGeneration::SetAllZero()
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = 0.0f;
}

void ASimJPHeightFieldGeneration::ScaleAndTranslate(float scale, float offset)
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = m_ppData[x][y] * scale + offset;
}

void ASimJPHeightFieldGeneration::Scale(float scale)
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            m_ppData[x][y] *= scale;
}

// heights are 0..1 here
void ASimJPHeightFieldGeneration::Invert()
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = 1.0f - m_ppData[x][y];
}

void ASimJPHeightFieldGeneration::ChopNegative()
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            if (m_ppData[x][y] < 0.0f)
                m_ppData[x][y] = 0.0f;
}

void ASimJPHeightFieldGeneration::ChopAboveOne()
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            if (m_ppData[x][y] > 1.0f)
                m_ppData[x][y] = 1.0f;
}

// The difference between the highest and the lowest point
float ASimJPHeightFieldGeneration::GetMagnitude()
{
    float max = -9000000.0f;
    float min = 9000000.0f;

    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
        {
            float height = m_ppData[x][y];
            if (max < height)
                max = height;
            if (height < min)
                min = height;
        }

    return max - min;
}

// Rescales the heights to 0..1
void ASimJPHeightFieldGeneration::Normalize()
{
    float max = -9000000.0f;
    float min = 9000000.0f;
    int x;
    int y;

    for (x = 0; x < m_sWidth; x++)
        for (y = 0; y < m_sHeight; y++)
        {
            float height = m_ppData[x][y];
            if (max < height)
                max = height;
            if (height < min)
                min = height;
        }

    float range = max - min;
    range = range == 0.0f ? 1.0f : range;
    float scale = 1.0f / range;

    for (x = 0; x < m_sWidth; x++)
        for (y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = (m_ppData[x][y] - min) * scale;
}

void ASimJPHeightFieldGeneration::LowerDepthResolution(int steps)
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = m_ppData[x][y] * (float)steps * (1.0f / (float)steps);
}

// Mirrors the grid about its diagonal. Every pair is visited twice, so a square grid comes back
// unchanged (the original's own bug, kept)
void ASimJPHeightFieldGeneration::FlipXY()
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
        {
            float height = m_ppData[x][y];
            m_ppData[x][y] = m_ppData[y][x];
            m_ppData[y][x] = height;
        }
}

ASimJPHeightFieldGeneration* ASimJPHeightFieldGeneration::Copy()
{
    ASimJPHeightFieldGeneration* pCopy = new ASimJPHeightFieldGeneration(m_sWidth, m_sHeight);

    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
            pCopy->m_ppData[x][y] = m_ppData[x][y];

    return pCopy;
}

// Smooths each point towards the average of the size x size square around it, the more the lower
// the point: a point keeps its own height in proportion to that height, capped at 1 - threshold.
void ASimJPHeightFieldGeneration::HeightBasedSmooth(int size, float threshold)
{
    if (!m_ppScratchData)
        EnableScratchPad();

    if (size >= m_sWidth)
        size = m_sWidth - 1;
    if (size >= m_sHeight)
        size = m_sHeight - 1;

    int half = size >> 1;

    for (int x = 0; x < m_sWidth; x++)
    {
        int startX = x - half;
        if (startX < 0)
            startX = 0;

        for (int y = 0; y < m_sHeight; y++)
        {
            float weight = m_ppData[x][y];
            if (1.0f - weight < threshold)
                weight = 1.0f - threshold;

            float sum = 0.0f;
            float count = 0.0f;

            int startY = y - half;
            if (startY < 0)
                startY = 0;

            for (int i = startX; i < m_sWidth; i++)
            {
                if (i > x + half)
                    break;
                for (int j = startY; j < m_sHeight; j++)
                {
                    if (j > y + half)
                        break;
                    count += 1.0f;
                    sum += m_ppData[i][j];
                }
            }

            if (count <= 0.0f)
                count = 1.0f;
            m_ppScratchData[x][y] = weight * weight + (1.0f - weight) * (sum / count);
        }
    }

    SwapBuffers();
}

// Sobel edge strength of pSource, a grid 21 floats wide with a one-point border all round: each
// point becomes the larger of the absolute horizontal and vertical gradients
void ASimJPHeightFieldGeneration::SobelDualEdgeMask(float* pSource)
{
    for (unsigned int y = 0; y < m_sHeight; y++)
    {
        for (unsigned int x = 0; x < m_sWidth; x++)
        {
            float* pAbove = &pSource[y * 21 + x + 1];
            float* pRow = pAbove + 21;
            float* pBelow = pRow + 21;
            float gx = (pRow[1] - pRow[-1]) * 2.0f + (pAbove[1] - pAbove[-1]) - pBelow[-1] + pBelow[1];
            float gy = (pBelow[0] - pAbove[0]) * 2.0f - (pAbove[1] + pAbove[-1]) + pBelow[-1] + pBelow[1];

            if (gx < 0.0f)
                gx = -gx;
            if (gy < 0.0f)
                gy = -gy;

            m_ppData[x][y] = (gy < gx) ? gx : gy;
        }
    }
}

// Zeroes a border of the given width all round, then fades the inside towards it: a point is
// scaled by 1 - (1 - c) to the power 2^(power - 1), c being how close it is to the centre along the
// axis where it is nearer an edge.
void ASimJPHeightFieldGeneration::SetEdgesZero(int border, int power)
{
    int x, y, i;
    int endX = m_sWidth - border;
    int endY = m_sHeight - border;

    for (x = 0; x < border; x++)
        for (y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = 0.0f;

    for (x = m_sWidth - border; x < m_sWidth; x++)
        for (y = 0; y < m_sHeight; y++)
            m_ppData[x][y] = 0.0f;

    for (x = border; x < m_sWidth - border; x++)
        for (y = 0; y < border; y++)
            m_ppData[x][y] = 0.0f;

    for (x = border; x < m_sWidth - border; x++)
        for (y = m_sHeight - border; y < m_sHeight; y++)
            m_ppData[x][y] = 0.0f;

    float halfX = 0.5f * (endX - border);
    float halfY = 0.5f * (endY - border);

    for (x = border; x < endX; x++)
    {
        // distance from the centre
        float distX = (float)(x - border);
        if (distX > halfX)
            distX = distX - halfX;
        else
            distX = halfX - distX;

        for (y = border; y < endY; y++)
        {
            float distY = (float)(y - border);
            if (distY > halfY)
                distY = distY - halfY;
            else
                distY = halfY - distY;

            float closenessX = 1.0f - distX * (1.0f / halfX);
            float closenessY = 1.0f - distY * (1.0f / halfY);
            float edge = 1.0f - ((closenessX < closenessY) ? closenessX : closenessY);

            for (i = 1; i < power; i++)
                edge *= edge;

            m_ppData[x][y] *= 1.0f - edge;
        }
    }
}

// Land above 10 counts its extra height as slope; the steps to the next point in x and in y add
// to it. A point can be built on when it is above sea level and that total is small enough.
bool ASimJPHeightFieldGeneration::IsBuildableArea(unsigned int x, unsigned int y)
{
    float height = m_ppData[x][y];

    if (height <= 0.0f)
        return false;

    float slope = 0.0f;
    if (height > 10.0f)
        slope = height - 10.0f;
    if ((int)x < m_sWidth - 1)
        slope += fabs(height - m_ppData[x + 1][y]);
    if ((int)y < m_sHeight - 1)
        slope += fabs(height - m_ppData[x][y + 1]);
    return slope * 0.5f > 1.5f ? false : true;
}

// The share of the points that are above the sea level, 0..1
float ASimJPHeightFieldGeneration::CalcPercentageLand(float seaLevel)
{
    float landCount = 0.0f;

    for (int y = 0; y < m_sHeight; y++)
        for (int x = 0; x < m_sWidth; x++)
            if (m_ppData[x][y] > seaLevel)
                landCount += 1.0f;

    return (1.0f / m_iSize) * landCount;
}

// Scales every point down by its city-block distance from the centre, so the island rises in the
// middle, then rescales to 0..1
void ASimJPHeightFieldGeneration::EmphasizeCenter(float strength)
{
    for (int x = 0; x < m_sWidth; x++)
        for (int y = 0; y < m_sHeight; y++)
        {
            float dx = (float)((m_sWidth >> 1) - x);
            if (dx < 0.0f)
                dx = -dx;
            float dy = (float)((m_sHeight >> 1) - y);
            if (dy < 0.0f)
                dy = -dy;
            float distance = (dy + dx) / (float)((m_sHeight + m_sWidth) >> 1);
            m_ppData[x][y] = (1.0f - distance) * m_ppData[x][y] * strength;
        }

    Normalize();
}

// The mean of the square of side size around (x, y), clipped to the grid
float ASimJPHeightFieldGeneration::AveragePoint(int x, int y, int size)
{
    int half = size >> 1;
    float sum = 0.0f;
    float count = 0.0f;

    for (int i = x - half < 0 ? 0 : x - half; i < m_sWidth && i <= x + half; i++)
        for (int j = y - half < 0 ? 0 : y - half; j < m_sHeight && j <= y + half; j++)
        {
            count += 1.0f;
            sum += m_ppData[i][j];
        }

    if (count <= 0.0f)
        count = 1.0f;
    return (1.0f / count) * sum;
}
