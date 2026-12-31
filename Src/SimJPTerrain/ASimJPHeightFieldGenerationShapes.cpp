// ASimJPHeightFieldGeneration: a circle, the blur of an area, and drawing lines thicker.
#define SIMJPTERRAIN_EXPORTS
#include <math.h>
#include "ASimJPHeightFieldGeneration.h"
#include "TMath.h"
#include "TVector.h"
#include "TMemory.h"
#include "TNewDelete.h"

extern float g_100244d0[3];   // the row sums of AverageWithoutEdgeCase for the usual size of 3 (no allocation)

// An ellipse in the middle of the grid, drawn with 1.0
void ASimJPHeightFieldGeneration::CreateCircle(unsigned int width, unsigned int height, bool fill)
{
    float step = Toshi::TMath::PI / (m_sWidth * 1.8625f);
    int centreX = (m_sWidth - 1) >> 1;
    int centreY = (m_sHeight - 1) >> 1;
    int radiusX = (width - 1) >> 1;
    int radiusY = (height - 1) >> 1;
    SetAllZero();
    for (float angle = 0.0f; angle < 2.0f * Toshi::TMath::PI; angle += step)
    {
        int x = centreX + (int)(cos(angle) * radiusX);
        int y = centreY + (int)(sin(angle) * radiusY);
        m_ppData[x][y] = 1.0f;
    }

    if (fill == true)
    {
        for (int y = 0; y < m_sHeight; y++)
        {
            bool closed = false;
            bool inside = false;
            for (int x = 0; x < m_sWidth; x++)
            {
                if (m_ppData[x][y] == 1.0f && !inside)
                {
                    while (m_ppData[++x][y] == 1.0f)
                    {
                    }
                    // Past the middle this was the only edge in the row
                    if (x >= radiusX)
                    {
                        closed = true;
                    }
                    inside = true;
                }
                else if (m_ppData[x][y] == 1.0f && inside == true)
                {
                    closed = true;
                    inside = false;
                }
                if (inside == true && !closed)
                {
                    m_ppData[x][y] = 1.0f;
                }
            }
        }
    }
}

// Each height becomes the average of the square around it. On the first and the last column the heights beside it do not
// count, and in between those above and below do not; there only the last row is done.
void ASimJPHeightFieldGeneration::SquareSmooth(int x0, int y0, int x1, int y1, int size)
{
    int half = size >> 1;
    for (int x = x0; x <= x1; x++)
    {
        bool between = x != x1 && x != x0;
        for (int y = y0; y < y1; y++)
        {
            if (between == true && y > 0)
            {
                y = m_sHeight - 1;
            }
            float total = 0.0f;
            float count = 0.0f;
            int startX = x - half;
            if (startX < 0)
            {
                startX = 0;
            }
            for (int i = startX; i < m_sWidth && i <= x + half; i++)
            {
                int startY = y - half;
                if (startY < 0)
                {
                    startY = 0;
                }
                for (int j = startY; j < m_sHeight && j <= y + half; j++)
                {
                    if (between == true && i == x && j > y0 && j < y1)
                    {
                        continue;
                    }
                    if (!between && j == y && i > x0 && i < x1)
                    {
                        continue;
                    }
                    count += 1.0f;
                    total += m_ppData[i][j];
                }
            }
            m_ppData[x][y] = total / (count > 0.0f ? count : 1.0f);
        }
    }
}

// Every height above the threshold becomes a cone. Type 0: thick in the middle of the grid, type 1: thick at its border.
void ASimJPHeightFieldGeneration::Thicken(float threshold, int size, ASimJPHeightFieldGenerationThickenType type, int minimum)
{
    unsigned char* marks = new unsigned char[m_iSize];
    int index = 0;
    int x;
    int y;
    for (x = 0; x < m_sWidth; x++)
    {
        for (y = 0; y < m_sHeight; y++)
        {
            if (m_ppData[x][y] >= threshold)
            {
                marks[index] = 1;
            }
            else
            {
                marks[index] = 0;
            }
            index++;
        }
    }

    for (x = 0; x < m_sWidth; x++)
    {
        for (y = 0; y < m_sHeight; y++)
        {
            if (marks[m_sWidth * y + x] != 1)
            {
                continue;
            }
            int radius;
            if (type == 0 || type == 1)
            {
                int distanceY = y > m_sHeight >> 1 ? y - (m_sHeight >> 1) : (m_sHeight >> 1) - y;
                int distanceX = x > m_sWidth >> 1 ? x - (m_sWidth >> 1) : (m_sWidth >> 1) - x;
                radius = (distanceY + distanceX) * size / ((m_sWidth + m_sHeight) >> 1);
                if (type == 0)
                {
                    radius = size - radius;
                }
            }
            else
            {
                radius = size;
            }
            if (radius < minimum)
            {
                radius = minimum;
            }

            int startX = x - radius;
            if (startX < 0)
            {
                startX = 0;
            }
            for (int i = startX; i < m_sWidth && i <= x + radius; i++)
            {
                int startY = y - radius;
                if (startY < 0)
                {
                    startY = 0;
                }
                for (int j = startY; j < m_sHeight && j <= y + radius; j++)
                {
                    float weightX = i > x ? radius - (i - x) : radius - (x - i);
                    float weightY = j > y ? radius - (j - y) : radius - (y - j);
                    float reach = radius;
                    float value = reach > 0.0f ? (weightY + weightX) / (reach + reach) : 0.0f;
                    m_ppData[i][j] = m_ppData[i][j] > value ? m_ppData[i][j] : value;
                }
            }
        }
    }
    delete[] marks;
}

// A box blur of size x size points (an odd size), written to the scratch grid, which then becomes the grid.
// rows[] is a ring of the averages of the rows in the window; points outside the grid are left out.
void ASimJPHeightFieldGeneration::Average(int size)
{
    if (!(size & 1))
    {
        size++;
    }
    float* rows = (float*)tmalloc(size * sizeof(float), 0, -1);
    if (!m_ppScratchData)
    {
        EnableScratchPad();
    }
    int i;
    for (i = 0; i < size; i++)
    {
        rows[i] = 0.0f;
    }
    int half = size >> 1;
    for (int x = 0; x < m_sWidth; x++)
    {
        float* out = m_ppScratchData[x];
        float rowCount = 0.0f;
        for (i = 0; i < size; i++)
        {
            rows[i] = 0.0f;
        }
        int startY = -half;
        if (startY < 0)
        {
            startY = 0;
        }
        int y;
        for (y = startY; y < m_sHeight && y <= half; y++)
        {
            int startX = x - half;
            if (startX < 0)
            {
                startX = 0;
            }
            float count = 0.0f;
            for (int j = startX; j < m_sWidth && j <= x + half; j++)
            {
                count += 1.0f;
                rows[y % size] += m_ppData[j][y];
            }
            rows[y % size] /= count > 0.0f ? count : 1.0f;
            rowCount += 1.0f;
        }
        for (y = 0; y < m_sHeight; y++)
        {
            int next = y + half + 1;
            rows[next % size] = 0.0f;
            float added = -1.0f;
            if (next < m_sHeight)
            {
                int left = x - half;
                if (left < 0)
                {
                    left = 0;
                }
                float points = 0.0f;
                for (int k = left; k < m_sWidth && k <= x + half; k++)
                {
                    points += 1.0f;
                    rows[next % size] += m_ppData[k][next];
                }
                rows[next % size] /= points > 0.0f ? points : 1.0f;
                added = 1.0f;
            }
            float total = 0.0f;
            for (i = 0; i < size; i++)
            {
                total += rows[i];
            }
            rowCount = rowCount + added > (float)size ? (float)size : rowCount + added;
            if (rowCount <= 0.0f)
            {
                rowCount = 1.0f;
            }
            out[y] = total / rowCount;
        }
    }
    tfree(rows);
    SwapBuffers();
}

// The same blur for a size that is no whole number: the points on the border of the window count less.
void ASimJPHeightFieldGeneration::AverageSubPixel(float size)
{
    float fraction = fabs((size - 1.0f) * 0.5f - (int)((size - 1.0f) * 0.5f));
    float length = sqrt(fraction * fraction * 2.0f + 1.0f);
    float innerWeight = 1.0f / length;
    float borderWeight = fraction / length;
    int points = (int)size;
    if (!(points & 1))
    {
        points--;
    }
    points += 2;
    float* rows = (float*)tmalloc(points * sizeof(float), 0, -1);
    if (!m_ppScratchData)
    {
        EnableScratchPad();
    }
    int i;
    for (i = 0; i < points; i++)
    {
        rows[i] = 0.0f;
    }
    int half = points >> 1;
    for (int x = 0; x < m_sWidth; x++)
    {
        short rowCount = 0;
        for (i = 0; i < points; i++)
        {
            rows[i] = 0.0f;
        }
        int startY = -half;
        if (startY < 0)
        {
            startY = 0;
        }
        int y;
        for (y = startY; y < m_sHeight && y <= half; y++)
        {
            int startX = x - half;
            if (startX < 0)
            {
                startX = 0;
            }
            float count = 0.0f;
            for (int j = startX; j < m_sWidth && j <= x + half; j++)
            {
                float weight = j == x - half || j == x + half || y == -half || y == half ? borderWeight : innerWeight;
                count += 1.0f;
                rows[y % points] += weight * m_ppData[j][y];
            }
            rows[y % points] /= count > 0.0f ? count : 1.0f;
            rowCount++;
        }
        for (y = 0; y < m_sHeight; y++)
        {
            int next = y + half + 1;
            rows[next % points] = 0.0f;
            if (next < m_sHeight)
            {
                int left = x - half;
                if (left < 0)
                {
                    left = 0;
                }
                for (int k = left; k < m_sWidth && k <= x + half; k++)
                {
                    // The original compares the new row with the borders of the old window, so it never counts as a border row
                    float weight = k == x - half || k == x + half || next == y - half || next == y + half ? borderWeight : innerWeight;
                    rows[next % points] += weight * m_ppData[k][next];
                }
                rowCount++;
            }
            else
            {
                rowCount--;
            }
            float total = 0.0f;
            for (i = 0; i < points; i++)
            {
                total += rows[i];
            }
            if (rowCount > points)
            {
                rowCount = points;
            }
            if (rowCount <= 0)
            {
                rowCount = 1;
            }
            SetScratchData(x, y, total / rowCount);
        }
    }
    SwapBuffers();
    tfree(rows);
}

// The same blur without the border: points closer than size / 2 to an edge of the grid keep their height
void ASimJPHeightFieldGeneration::AverageWithoutEdgeCase(int size)
{
    if (!(size & 1))
    {
        size++;
    }
    float* rows;
    if (size == 3)
    {
        rows = g_100244d0;
    }
    else
    {
        rows = (float*)tmalloc(size * sizeof(float), 0, -1);
    }
    int half = size >> 1;
    float scale = 1.0f / (float)(size * size);
    int i;
    for (i = 0; i < size; i++)
    {
        rows[i] = 0.0f;
    }
    for (int x = half; x < m_sWidth - half; x++)
    {
        float* out = m_ppScratchData[x];
        for (i = 0; i < size; i++)
        {
            rows[i] = 0.0f;
        }
        int y;
        for (y = 0; y <= half; y++)
        {
            for (int j = x - half; j <= x + half; j++)
            {
                rows[y % size] += m_ppData[j][y];
            }
            rows[y % size] *= scale;
        }
        for (y = half; y < m_sHeight - half; y++)
        {
            int next = y + 1;
            if (next < m_sHeight)
            {
                rows[next % size] = 0.0f;
                for (int k = x - half; k <= x + half; k++)
                {
                    rows[next % size] += m_ppData[k][next];
                }
                rows[next % size] *= scale;
                float total = 0.0f;
                for (i = 0; i < size; i++)
                {
                    total += rows[i];
                }
                out[y] = total;
            }
            else
            {
                out[y] = m_ppData[x][y];
            }
        }
    }
    if (size != 3)
    {
        tfree(rows);
    }
    SwapBuffers();
}

// Blurs the points inside the ellipse around (centreX, centreY) with a size x size box (radiusY -1: a circle).
// The blurred heights go to a buffer first, so that every point is blurred from the original heights.
void ASimJPHeightFieldGeneration::AverageCircleRegion(int centreX, int centreY, int radiusX, int radiusY, int size)
{
    if (radiusY == -1)
    {
        radiusY = radiusX;
    }
    int x0 = centreX - radiusX;
    int x1 = centreX + radiusX;
    int y0 = centreY - radiusY;
    int y1 = centreY + radiusY;
    if (x0 < 0)
    {
        x0 = 0;
    }
    if (y0 < 0)
    {
        y0 = 0;
    }
    if (x1 >= m_sWidth)
    {
        x1 = m_sWidth - 1;
    }
    if (y1 >= m_sHeight)
    {
        y1 = m_sHeight - 1;
    }
    float* blurred = (float*)tmalloc((x1 - x0 + 1) * (y1 - y0 + 1) * sizeof(float), 0, -1);
    int columns = x1 - x0 + 1;
    int half = size >> 1;
    int x;
    int y;
    for (x = x0; x <= x1; x++)
    {
        float dx = (float)(centreX - x);
        int startX = x - half;
        if (startX < 0)
        {
            startX = 0;
        }
        for (y = y0; y <= y1; y++)
        {
            float dy = (float)(centreY - y);
            float distance = (float)sqrt(dy * dy + dx * dx);
            float scale = 1.0f / distance;
            float edgeX = scale * dx * (float)radiusX;
            float edgeY = dy * scale * (float)radiusY;
            // the point of the ellipse in the same direction: points beyond it keep their height
            if ((int)(float)sqrt(edgeY * edgeY + edgeX * edgeX) < (int)distance)
            {
                blurred[(y - y0) * columns + x - x0] = m_ppData[x][y];
            }
            else
            {
                float total = 0.0f;
                int count = 0;
                int startY = y - half;
                if (startY < 0)
                {
                    startY = 0;
                }
                for (int i = startX; i < m_sWidth && i <= x + half; i++)
                {
                    for (int j = startY; j < m_sHeight && j <= y + half; j++)
                    {
                        count++;
                        total += m_ppData[i][j];
                    }
                }
                if (count < 1)
                {
                    count = 1;
                }
                blurred[(y - y0) * columns + x - x0] = total / (float)count;
            }
        }
    }
    for (x = x0; x <= x1; x++)
    {
        for (y = y0; y <= y1; y++)
        {
            m_ppData[x][y] = blurred[(y - y0) * columns + x - x0];
        }
    }
    tfree(blurred);
}

// Whether mountain number "index" (at its position plus the offset) fits: its circle, 4 wider than its radius,
// must lie inside the width x height map, keep clear of the other mountains (70% of both radii) and
// stand on land all round, at the full and at 70% of its radius.
bool ASimJPHeightFieldGeneration::DoesMountainFit(unsigned int width, unsigned int height, const Toshi::TVector2* positions,
                                                  float* radii, int count, int index, float offsetX, float offsetY)
{
    float step = Toshi::TMath::PI * 0.0625f;
    float x = positions[index].x + offsetX;
    float y = positions[index].y + offsetY;
    float radius = 4.0f + radii[index];
    if (x - radius >= 0.0f && y - radius >= 0.0f && radius + x < width && radius + y < height)
    {
        for (int i = 0; i < count; i++)
        {
            if (i != index)
            {
                float dx = positions[i].x - x;
                float dy = positions[i].y - y;
                if (dx < 0.0f)
                {
                    dx = -dx;
                }
                if (dy < 0.0f)
                {
                    dy = -dy;
                }
                Toshi::TVector2 distance(dx, dy);
                double minimum = radii[i] * 0.7f + 0.7f * radius;
                if (distance.MagnitudeSq() < minimum * minimum)
                {
                    return false;
                }
            }
        }
        for (float angle = 0.0f; angle < Toshi::TMath::PI * 2.0f; angle += step)
        {
            float cosine = (float)cos(angle);
            float sine = (float)sin(angle);
            int gridX = (int)((cosine * radius + x) * (m_sWidth / (float)width));
            int gridY = (int)((sine * radius + y) * (m_sHeight / (double)height));
            if (m_ppScratchData[gridX][gridY] == 0.65432f)
            {
                return false;
            }
            gridX = (int)((cosine * radius * 0.7f + x) * (m_sWidth / (float)width));
            gridY = (int)((0.7f * sine * radius + y) * (m_sHeight / (double)height));
            if (m_ppData[gridX][gridY] <= 0.05f)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}

// The diamond-square fractal between the corners. Called with level 0 it runs level after level until no cell is left to split,
// with half the roughness on each; the other calls walk down to the current level and fill in one step of it: first the centres of
// all the cells (squares), then the middles of their left and top edges (diamonds). With m_unk1C set, heights below m_unk20 (the
// sea) stay as they are, and a height is only ever raised.
bool ASimJPHeightFieldGeneration::FastDiamondSquare(unsigned short top, unsigned short bottom, unsigned short left, unsigned short right,
                                                    unsigned short level)
{
    static int s_iLevel;
    static bool s_bCentres;
    static unsigned short s_usLeft;
    static unsigned short s_usTop;
    static unsigned short s_usBottom;
    static unsigned short s_usRight;

    unsigned short middleX = left + ((right - left) >> 1);
    unsigned short middleY = bottom + ((top - bottom) >> 1);
    if (top == bottom || left == right)
    {
        return false;
    }
    if (level == 0)
    {
        s_iLevel = 1;
        s_usTop = top;
        s_usBottom = bottom;
        s_usLeft = left;
        s_usRight = right;
        bool split = true;
        do
        {
            s_bCentres = true;
            FastDiamondSquare(top, middleY, left, middleX, 1);
            FastDiamondSquare(top, middleY, middleX, right, 1);
            FastDiamondSquare(middleY, bottom, left, middleX, 1);
            FastDiamondSquare(middleY, bottom, middleX, right, 1);
            s_bCentres = false;
            bool leftSplit = FastDiamondSquare(top, middleY, left, middleX, 1);
            bool rightSplit = FastDiamondSquare(top, middleY, middleX, right, 1);
            FastDiamondSquare(middleY, bottom, left, middleX, 1);
            FastDiamondSquare(middleY, bottom, middleX, right, 1);
            if (!leftSplit && !rightSplit)
            {
                split = false;
            }
            s_iLevel++;
            m_unk18 *= 0.5f;
        } while (split);
    }
    else if (level == s_iLevel)
    {
        if (s_bCentres != true)
        {
            if (right == left + 1 && top == bottom + 1)
            {
                return false;
            }
            float topValue;
            float leftValue;
            if (m_unk1C == true)
            {
                topValue = (m_ppScratchData[left][top] + m_ppScratchData[right][top]) * 0.5f;
                leftValue = (m_ppScratchData[left][top] + m_ppScratchData[left][bottom]) * 0.5f;
            }
            else
            {
                topValue = (m_ppData[left][top] + m_ppData[right][top] + m_ppData[middleX][middleY]) * 0.33f;
                leftValue = (m_ppData[left][top] + m_ppData[left][bottom] + m_ppData[middleX][middleY]) * 0.33f;
            }
            topValue += m_oRand.GetFloat2() * m_unk18;
            leftValue += m_oRand.GetFloat2() * m_unk18;
            if (right == left + 1)
            {
                if (m_unk1C == true)
                {
                    if (left == s_usLeft && m_ppData[left][middleY] < leftValue)
                    {
                        leftValue = m_ppData[left][middleY];
                    }
                    if (top == s_usTop && m_ppData[right][top] < topValue)
                    {
                        topValue = m_ppData[right][top];
                    }
                    if (m_ppData[left][middleY] < m_unk20)
                    {
                        m_ppScratchData[left][middleY] = m_ppData[left][middleY];
                    }
                    else
                    {
                        m_ppScratchData[left][middleY] = leftValue;
                        if (m_ppData[left][middleY] < leftValue)
                        {
                            m_ppData[left][middleY] = leftValue;
                        }
                    }
                    if (m_ppData[right][top] < m_unk20)
                    {
                        m_ppScratchData[right][top] = m_ppData[right][top];
                    }
                    else
                    {
                        m_ppScratchData[right][top] = topValue;
                        if (m_ppData[right][top] < topValue)
                        {
                            m_ppData[right][top] = topValue;
                        }
                    }
                }
                else
                {
                    m_ppScratchData[left][middleY] = leftValue;
                    m_ppScratchData[right][top] = topValue;
                    m_ppData[left][middleY] = leftValue;
                    m_ppData[right][top] = topValue;
                }
            }
            else if (top == bottom + 1)
            {
                if (m_unk1C == true)
                {
                    if (left == s_usLeft && m_ppData[left][bottom] < leftValue)
                    {
                        leftValue = m_ppData[left][bottom];
                    }
                    if (top == s_usTop && m_ppData[middleX][top] < topValue)
                    {
                        topValue = m_ppData[middleX][top];
                    }
                    if (m_ppData[left][bottom] < m_unk20)
                    {
                        m_ppScratchData[left][bottom] = m_ppData[left][bottom];
                    }
                    else
                    {
                        m_ppScratchData[left][bottom] = leftValue;
                        if (m_ppData[left][bottom] < leftValue)
                        {
                            m_ppData[left][bottom] = leftValue;
                        }
                    }
                    if (m_ppData[middleX][top] < m_unk20)
                    {
                        m_ppScratchData[middleX][top] = m_ppData[middleX][top];
                    }
                    else
                    {
                        m_ppScratchData[middleX][top] = topValue;
                        if (m_ppData[middleX][top] < topValue)
                        {
                            m_ppData[middleX][top] = topValue;
                        }
                    }
                }
                else
                {
                    m_ppScratchData[left][bottom] = leftValue;
                    m_ppScratchData[middleX][top] = topValue;
                    m_ppData[left][bottom] = leftValue;
                    m_ppData[middleX][top] = topValue;
                }
            }
            else
            {
                if (m_unk1C == true)
                {
                    if (left == s_usLeft && m_ppData[left][middleY] < leftValue)
                    {
                        leftValue = m_ppData[left][middleY];
                    }
                    if (top == s_usTop && m_ppData[middleX][top] < topValue)
                    {
                        topValue = m_ppData[middleX][top];
                    }
                    if (m_ppData[left][middleY] < m_unk20)
                    {
                        m_ppScratchData[left][middleY] = m_ppData[left][middleY];
                    }
                    else
                    {
                        m_ppScratchData[left][middleY] = leftValue;
                        if (m_ppData[left][middleY] < leftValue)
                        {
                            m_ppData[left][middleY] = leftValue;
                        }
                    }
                    if (m_ppData[middleX][top] < m_unk20)
                    {
                        m_ppScratchData[middleX][top] = m_ppData[middleX][top];
                    }
                    else
                    {
                        m_ppScratchData[middleX][top] = topValue;
                        if (m_ppData[middleX][top] < topValue)
                        {
                            m_ppData[middleX][top] = topValue;
                        }
                    }
                }
                else
                {
                    m_ppScratchData[left][middleY] = leftValue;
                    m_ppScratchData[middleX][top] = topValue;
                    m_ppData[left][middleY] = leftValue;
                    m_ppData[middleX][top] = topValue;
                }
            }
            return true;
        }
        float value;
        if (m_unk1C == true)
        {
            value = (m_ppScratchData[left][top] + m_ppScratchData[right][top] + m_ppScratchData[left][bottom] +
                     m_ppScratchData[right][bottom]) * 0.25f;
        }
        else
        {
            value = (m_ppData[left][top] + m_ppData[right][top] + m_ppData[left][bottom] + m_ppData[right][bottom]) * 0.25f;
        }
        value += m_oRand.GetFloat2() * m_unk18;
        if (right == left + 1 && top == bottom + 1)
        {
            return false;
        }
        if (right == left + 1)
        {
            if (m_unk1C == true)
            {
                if (m_ppData[right][middleY] < m_unk20)
                {
                    m_ppScratchData[right][middleY] = m_ppData[right][middleY];
                }
                else
                {
                    m_ppScratchData[right][middleY] = value;
                    if (m_ppData[right][middleY] < value)
                    {
                        m_ppData[right][middleY] = value;
                    }
                }
                if (m_ppData[left][middleY] < m_unk20)
                {
                    m_ppScratchData[left][middleY] = m_ppData[left][middleY];
                }
                else
                {
                    m_ppScratchData[left][middleY] = value;
                    if (m_ppData[left][middleY] < value)
                    {
                        m_ppData[left][middleY] = value;
                    }
                }
            }
            else
            {
                m_ppScratchData[right][middleY] = value;
                m_ppScratchData[left][middleY] = value;
                m_ppData[left][middleY] = value;
                m_ppData[right][middleY] = value;
            }
        }
        else if (top == bottom + 1)
        {
            if (m_unk1C == true)
            {
                if (m_ppData[middleX][top] < m_unk20)
                {
                    m_ppScratchData[middleX][top] = m_ppData[middleX][top];
                }
                else
                {
                    m_ppScratchData[middleX][top] = value;
                    if (m_ppData[middleX][top] < value)
                    {
                        m_ppData[middleX][top] = value;
                    }
                }
                if (m_ppData[middleX][bottom] < m_unk20)
                {
                    m_ppScratchData[middleX][bottom] = m_ppData[middleX][bottom];
                }
                else
                {
                    m_ppScratchData[middleX][bottom] = value;
                    if (m_ppData[middleX][bottom] < value)
                    {
                        m_ppData[middleX][bottom] = value;
                    }
                }
            }
            else
            {
                m_ppScratchData[middleX][top] = value;
                m_ppScratchData[middleX][bottom] = value;
                m_ppData[middleX][top] = value;
                m_ppData[middleX][bottom] = value;
            }
        }
        else
        {
            if (m_unk1C == true)
            {
                if (m_ppData[middleX][middleY] < m_unk20)
                {
                    m_ppScratchData[middleX][middleY] = m_ppData[middleX][middleY];
                }
                else
                {
                    m_ppScratchData[middleX][middleY] = value;
                    if (m_ppData[middleX][middleY] < value)
                    {
                        m_ppData[middleX][middleY] = value;
                    }
                }
            }
            else
            {
                m_ppScratchData[middleX][middleY] = value;
                m_ppData[middleX][middleY] = value;
            }
        }
        return true;
    }
    else if (level < s_iLevel)
    {
        bool topLeft = FastDiamondSquare(top, middleY, left, middleX, level + 1);
        bool topRight = FastDiamondSquare(top, middleY, middleX, right, level + 1);
        bool bottomLeft = FastDiamondSquare(middleY, bottom, left, middleX, level + 1);
        bool bottomRight = FastDiamondSquare(middleY, bottom, middleX, right, level + 1);
        return topLeft || topRight || bottomLeft || bottomRight;
    }
    return false;
}

// Lays another grid over this one. The position says how the two line up when the other one is smaller: 0 in the middle, 1 at the
// first corner, 2 and 3 at the end of one side, 4 at the last corner, 5 with the given offset. With "onlyLand" only points above 0
// change. The last column and the last row of this grid are never touched.
void ASimJPHeightFieldGeneration::Add(ASimJPHeightFieldGeneration* other, ASimJPHeightFieldGenerationPosEnum position,
                                      ASimJPHeightFieldGenerationOperEnum operation, float strength, int startX, int startY, bool onlyLand)
{
    int left = 0;
    int bottom = 0;
    int offsetX = 0;
    int offsetY = 0;
    bool narrower = other->m_sWidth - m_sWidth < 0;
    bool lower = other->m_sHeight - m_sHeight < 0;
    if (position == 0)
    {
        // The original takes the heights for x and the widths for y; it makes no difference for the square grids in the game
        left = narrower ? m_sHeight / 2 - other->m_sHeight / 2 : 0;
        offsetX = narrower ? other->m_sHeight / 2 - m_sHeight / 2 : m_sHeight / 2 - other->m_sHeight / 2;
        bottom = lower ? m_sWidth / 2 - other->m_sWidth / 2 : 0;
        offsetY = narrower ? other->m_sWidth / 2 - m_sWidth / 2 : m_sWidth / 2 - other->m_sWidth / 2;
    }
    else if (position == 1)
    {
        left = 0;
        bottom = 0;
        offsetX = 0;
        offsetY = 0;
    }
    else if (position == 3)
    {
        left = 0;
        offsetX = 0;
        bottom = lower ? m_sHeight - other->m_sHeight : 0;
        offsetY = lower ? -(m_sHeight - other->m_sHeight) : 0;
    }
    else if (position == 2)
    {
        left = narrower ? m_sWidth - other->m_sWidth : 0;
        offsetX = narrower ? -(m_sHeight - other->m_sHeight) : m_sHeight - other->m_sHeight;
        bottom = 0;
        offsetY = 0;
    }
    else if (position == 4)
    {
        left = narrower ? m_sWidth - other->m_sWidth : 0;
        offsetX = narrower ? -(m_sHeight - other->m_sHeight) : m_sHeight - other->m_sHeight;
        bottom = lower ? m_sHeight - other->m_sHeight : 0;
        offsetY = narrower ? -bottom : 0;
    }
    else if (position == 5)
    {
        left = startX;
        bottom = startY;
        offsetX = -startX;
        offsetY = -startY;
    }

    int right = narrower ? other->m_sWidth + left : m_sWidth;
    int top = lower ? other->m_sHeight + bottom : m_sHeight;
    if (left < 0)
    {
        left = 0;
    }
    if (bottom < 0)
    {
        bottom = 0;
    }
    if (right >= m_sWidth)
    {
        right = m_sWidth - 1;
    }
    if (top >= m_sHeight)
    {
        top = m_sHeight - 1;
    }

    float value = 0.0f;
    for (int x = left; x < right; x++)
    {
        for (int y = bottom; y < top; y++)
        {
            switch (operation)
            {
            case 0:         // the average
                value = m_ppData[x][y];
                if (onlyLand != true || value > 0.0f)
                {
                    value = (other->m_ppData[x + offsetX][y + offsetY] + value) * 0.5f;
                    m_ppData[x][y] = value;
                }
                break;
            case 1:         // a copy; the original forgets to read the height first, so it tests the last point that another case read
                if (onlyLand != true || value > 0.0f)
                {
                    m_ppData[x][y] = other->m_ppData[x + offsetX][y + offsetY];
                }
                break;
            case 2:         // a blend
                value = other->m_ppData[x + offsetX][y + offsetY] * strength + m_ppData[x][y] * (1.0f - strength);
                m_ppData[x][y] = value;
                break;
            case 3:         // the higher one
                value = m_ppData[x][y];
                if ((onlyLand != true || value > 0.0f) && other->m_ppData[x + offsetX][y + offsetY] > value)
                {
                    m_ppData[x][y] = other->m_ppData[x + offsetX][y + offsetY];
                }
                break;
            case 4:         // the lower one
                value = m_ppData[x][y];
                if ((onlyLand != true || value > 0.0f) && other->m_ppData[x + offsetX][y + offsetY] < value)
                {
                    m_ppData[x][y] = other->m_ppData[x + offsetX][y + offsetY];
                }
                break;
            case 5:         // the average where the other one is higher
                value = m_ppData[x][y];
                if ((onlyLand != true || value > 0.0f) && other->m_ppData[x + offsetX][y + offsetY] > value)
                {
                    m_ppData[x][y] = (other->m_ppData[x + offsetX][y + offsetY] + value) * 0.5f;
                }
                break;
            case 6:         // the sum where the other one is higher
                value = m_ppData[x][y];
                if ((onlyLand != true || value > 0.0f) && x + offsetX >= 0 && y + offsetY >= 0 &&
                    other->m_ppData[x + offsetX][y + offsetY] > value)
                {
                    m_ppData[x][y] = other->m_ppData[x + offsetX][y + offsetY] * strength + value;
                }
                break;
            case 7:         // the sum
                value = m_ppData[x][y];
                if (onlyLand != true || value > 0.0f)
                {
                    m_ppData[x][y] = other->m_ppData[x + offsetX][y + offsetY] * strength + value;
                }
                break;
            case 8:         // the other one as a factor
                value = m_ppData[x][y];
                if (onlyLand != true || value > 0.0f)
                {
                    m_ppData[x][y] = other->m_ppData[x + offsetX][y + offsetY] * strength * value + value;
                }
                break;
            }
        }
    }
}
