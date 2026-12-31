// ASimJPHeightFieldGeneration: the shape of the island, one mountain, where the mountains stand and where a river runs.
// They call the other functions of the class out of line.
#define SIMJPTERRAIN_EXPORTS
#include <math.h>
#include "APerlinNoise.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPRiverGeneration.h"
#include "ASimJPTendrilsGeneration.h"
#include "TKernelInterface.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TVector.h"

// A mountain in the square of the given size at (x, y): several diamond-square fractals on top of each other, the first over the
// whole square and the others smaller, at random places in it. With "ridges" tendrils that run down from each top are added.
void ASimJPHeightFieldGeneration::CreateMountain(int noOfOctaves, int x, int y, int size, float height, float roughness, bool ridges,
                                                 bool keepLower)
{
    ASimJPTendrilsGeneration** tendrils = new ASimJPTendrilsGeneration*[noOfOctaves];
    float* sizes = new float[noOfOctaves];
    Toshi::TVector2* positions = new Toshi::TVector2[noOfOctaves];
    float fullSize = size;
    if (!m_ppScratchData)
    {
        EnableScratchPad();
    }
    m_unk1C = false;
    sizes[0] = size;
    int i;
    for (i = 1; i < noOfOctaves; i++)
    {
        sizes[i] = fullSize * 0.65f - i * fullSize * 0.07f * m_oRand.GetFloat();
        if (sizes[i] <= 12.0f || sizes[i] >= fullSize)
        {
            float smallSize = m_oRand.GetFloat() * 12.0f + 8.0f;
            if (smallSize < fullSize)
            {
                sizes[i] = smallSize;
            }
            else if (fullSize - 1.0f >= 2.0f)
            {
                sizes[i] = fullSize - 1.0f;
            }
            else
            {
                sizes[i] = 2.0f;
            }
        }
    }
    m_unk1C = keepLower;

    float ground = 0.0f;
    for (i = 0; i < noOfOctaves; i++)
    {
        positions[i].x = (fullSize - sizes[i]) * m_oRand.GetFloat() + x;
        positions[i].y = (fullSize - sizes[i]) * m_oRand.GetFloat() + y;
        if (i == 0)
        {
            ground = m_ppData[(int)positions[0].x][(int)positions[0].y];
        }
        int left = (int)positions[i].x;
        int bottom = (int)positions[i].y;
        int length = (int)sizes[i];
        if (length > 0)
        {
            int middleX = left + (length >> 1);
            int middleY = (length >> 1) + bottom;
            m_ppScratchData[middleX][middleY] = sizes[i] * height - 2.0f + ground;
            m_ppData[middleX][middleY] = Toshi::TMath::Max(m_ppData[middleX][middleY], m_ppScratchData[middleX][middleY]);
            int top = bottom + length;
            int right = length + left;
            // The border starts below the ground, so that the mountain fades into it
            m_ppScratchData[left][bottom] = m_ppData[left][bottom] - 2.828f;
            m_ppScratchData[left][top] = m_ppData[left][top] - 2.828f;
            m_ppScratchData[right][bottom] = m_ppData[right][bottom] - 2.828f;
            m_ppScratchData[right][top] = m_ppData[right][top] - 2.828f;
            m_ppScratchData[middleX][bottom] = m_ppData[middleX][bottom] - 2.0f;
            m_ppScratchData[middleX][top] = m_ppData[middleX][top] - 2.0f;
            m_ppScratchData[left][middleY] = m_ppData[left][middleY] - 2.0f;
            m_ppScratchData[right][middleY] = m_ppData[right][middleY] - 2.0f;
            m_unk18 = sizes[i] * 0.07f * roughness;
            FastDiamondSquare(top, bottom, left, right, 0);
        }
    }

    if (ridges)
    {
        for (i = 0; i < noOfOctaves; i++)
        {
            int ridgeX = (int)positions[i].x;
            int ridgeY = (int)positions[i].y;
            int ridgeSize = (int)sizes[i];
            tendrils[i] = new ASimJPTendrilsGeneration((int)(sizes[i] * 0.05515625f), 0.2f, 8, 3, 0.5f, 1.0f, 20, 0.6f);
            ConvertToHeightField(tendrils[i], ridgeSize, ridgeSize, ridgeX + (ridgeSize >> 1), ridgeY + (ridgeSize >> 1), true, 2.5f,
                                 5.0f);
        }
        for (i = 0; i < noOfOctaves; i++)
        {
            delete tendrils[i];
        }
    }
    delete[] tendrils;
    delete[] sizes;
    delete[] positions;
}

// Finds places and radii for "count" mountains in the width x height map, so that the land left free around them is between the two
// parts of all land. Each mountain grows until it touches something, moves aside to grow further, and at last some radii are
// changed at random until the free land fits.
void ASimJPHeightFieldGeneration::CalcMountainInfo(unsigned int width, unsigned int height, Toshi::TVector2* positions, float*& radii,
                                                   int count, int maxRadius, float minPercentBuildable, float maxPercentBuildable)
{
    float land = CalcPercentageLand(0.125f);
    float landArea = width * height * land;
    float scaleX = m_sWidth / (float)width;
    float scaleY = m_sHeight / (float)height;
    int i;
    for (i = 0; i < count; i++)
    {
        radii[i] = 0.0f;
    }
    for (i = 0; i < count; i++)
    {
        while (m_ppData[(int)(positions[i].x * scaleX)][(int)(positions[i].y * scaleY)] <= 0.5f)
        {
            positions[i].x = (m_oRand.GetFloat() * 0.5f + 0.25f) * width;
            positions[i].y = (m_oRand.GetFloat() * 0.5f + 0.25f) * height;
        }
        radii[i] = 2.0f;
        while (DoesMountainFit(width, height, positions, radii, count, i, 0.0f, 0.0f) == true && radii[i] <= maxRadius)
        {
            radii[i] += 1.0f;
        }
        radii[i] -= 1.0f;
        if (radii[i] <= 1.0f)
        {
            // No room here: try this mountain again somewhere else
            positions[i].x = (m_oRand.GetFloat() * 0.5f + 0.25f) * width;
            positions[i].y = (m_oRand.GetFloat() * 0.5f + 0.25f) * height;
            i--;
        }
    }

    float maximum = maxRadius;
    for (int pass = 0; pass < 20; pass++)
    {
        for (i = 0; i < count; i++)
        {
            float offset;
            // The original tests the same side twice; it should have been -offset the second time.
            for (offset = 10.0f; offset >= 0.0f; offset -= 1.0f)
            {
                if (radii[i] < maximum)
                {
                    if (DoesMountainFit(width, height, positions, radii, count, i, offset, 0.0f) == true)
                    {
                        positions[i].x += offset;
                        radii[i] += 1.0f;
                        break;
                    }
                    if (DoesMountainFit(width, height, positions, radii, count, i, offset, 0.0f) == true)
                    {
                        positions[i].x -= offset;
                        radii[i] += 1.0f;
                        break;
                    }
                }
            }
            for (offset = 10.0f; offset >= 0.0f; offset -= 1.0f)
            {
                if (radii[i] < maximum)
                {
                    if (DoesMountainFit(width, height, positions, radii, count, i, 0.0f, offset) == true)
                    {
                        positions[i].y += offset;
                        radii[i] += 1.0f;
                        break;
                    }
                    if (DoesMountainFit(width, height, positions, radii, count, i, 0.0f, -offset) == true)
                    {
                        positions[i].y -= offset;
                        radii[i] += 1.0f;
                        break;
                    }
                }
            }
            radii[i] = Toshi::TMath::Min(radii[i], maximum);

            int steps = 0;
            while (DoesMountainFit(width, height, positions, radii, count, i, 0.0f, 0.0f) == true && radii[i] <= maximum && steps <= 8)
            {
                steps++;
                radii[i] += 1.0f;
            }
            radii[i] -= 1.0f;
            radii[i] = Toshi::TMath::Min(radii[i], maximum);

            float freeArea = landArea;
            int mountain;
            for (mountain = 0; mountain < count; mountain++)
            {
                freeArea -= radii[mountain] * radii[mountain] * Toshi::TMath::PI;
            }
            float percent = freeArea / landArea;
            if (percent <= maxPercentBuildable)
            {
                int tries = 0;
                while ((percent < minPercentBuildable || percent > maxPercentBuildable) && tries <= 100)
                {
                    int index = m_oRand.GetInt(count);
                    if (radii[index] > 6.0f)
                    {
                        if (percent > maxPercentBuildable)
                        {
                            radii[index] += 1.0f;
                            if (positions[index].x - radii[index] < 0.0f)
                            {
                                radii[index] -= 1.0f;
                            }
                            else if (positions[index].x + radii[index] >= width)
                            {
                                radii[index] -= 1.0f;
                            }
                            else if (positions[index].y - radii[index] < 0.0f)
                            {
                                radii[index] -= 1.0f;
                            }
                            else if (positions[index].y + radii[index] >= height)
                            {
                                radii[index] -= 1.0f;
                            }
                        }
                        else if (percent < minPercentBuildable)
                        {
                            radii[index] -= 1.0f;
                        }
                        radii[index] = Toshi::TMath::Max(radii[index], 1.0f);
                        radii[index] = Toshi::TMath::Min(radii[index], maximum);
                        freeArea = landArea;
                        for (mountain = 0; mountain < count; mountain++)
                        {
                            freeArea -= radii[mountain] * radii[mountain] * Toshi::TMath::PI;
                        }
                        percent = 1.0f / landArea * freeArea;
                        tries++;
                    }
                }
                // Done: leave both loops
                i = 30000;
                pass = 30000;
            }
        }
    }
}

// Draws the tendrils into the box of width x height points around (centreX, centreY). With "raise" they become ridges that are
// strongest at the centre: they lift ground above 0.1 and fall off to both sides within the radius. Without it a tendril is a line
// of points of height 1. The scratch grid holds what has been added so far, so that crossing ridges do not add up.
void ASimJPHeightFieldGeneration::ConvertToHeightField(ASimJPTendrilsGeneration* tendrils, int width, int height, int centreX, int centreY,
                                                       bool raise, float ridgeHeight, float radius)
{
    int halfWidth = width >> 1;
    int halfHeight = height >> 1;
    Toshi::TVector2 centre;
    centre.x = centreX;
    centre.y = centreY;
    Toshi::TVector2 half;
    half.x = halfWidth;
    half.y = halfHeight;
    tendrils->Normalize();
    int count = tendrils->GetNumberOfTendrils();
    int i;
    for (i = 0; i < count; i++)
    {
        tendrils->GetTendril(i)->ResetTraversal();
    }
    float falloff = radius / ((width + height) >> 1);
    int x;
    int y;
    int clearX = centreX - halfWidth - 5;
    if (clearX < 0)
    {
        clearX = 0;
    }
    for (x = clearX; x < halfWidth + centreX + 5; x++)
    {
        // The original uses half the width here too
        int clearY = centreY - halfWidth - 5;
        if (clearY < 0)
        {
            clearY = 0;
        }
        for (y = clearY; y < halfWidth + centreY + 5; y++)
        {
            m_ppScratchData[x][y] = 0.0f;
        }
    }

    for (i = 0; i < count; i++)
    {
        ASimJPTendrilsGeneration::ASimJPSingleTendril* tendril = tendrils->GetTendril(i)->GetNext();
        while (tendril)
        {
            Toshi::TVector2 start;
            start.x = tendril->m_fX;
            start.y = tendril->m_fY;
            Toshi::TVector2 direction;
            direction.x = tendril->m_fDirX;
            direction.y = tendril->m_fDirY;
            float step;
            if (fabs(direction.x) > fabs(direction.y))
            {
                step = 1.0f / (half.x * fabs(direction.x));
            }
            else
            {
                step = 1.0f / (half.y * fabs(direction.y));
            }
            for (float distance = 0.0f; distance <= tendril->m_fLength; distance += step)
            {
                Toshi::TVector2 point = start + direction * distance;
                float strength = 1.0f - (fabs(point.x) + fabs(point.y)) * 0.5f;
                point.Multiply(half);
                point.Add(centre);
                if (raise == true)
                {
                    int startX = (int)(point.x - radius);
                    int endX = (int)(point.x + radius);
                    if (endX > m_sWidth)
                    {
                        endX = m_sWidth - 1;
                    }
                    if (startX < 0)
                    {
                        startX = 0;
                    }
                    for (x = startX; x < endX; x++)
                    {
                        int startY = (int)(point.y - radius);
                        int endY = (int)(point.y + radius);
                        if (endY > m_sHeight)
                        {
                            endY = m_sHeight - 1;
                        }
                        if (startY < 0)
                        {
                            startY = 0;
                        }
                        for (y = startY; y < endY; y++)
                        {
                            float ground = m_ppData[x][y];
                            if (ground < 0.1f)
                            {
                                continue;
                            }
                            float fromCentreX = x > centreX ? x - centreX : centreX - x;
                            float fromCentreY = y > centreY ? y - centreY : centreY - y;
                            float reach = radius - (fromCentreY + fromCentreX) * falloff;
                            if (reach > 0.0f)
                            {
                                float weightX = x > point.x ? reach - (x - point.x) : reach - (point.x - x);
                                float weightY = y > point.y ? reach - (y - point.y) : reach - (point.y - y);
                                float weight = weightY + weightX;
                                if (weight > 0.0f)
                                {
                                    float added = weight > reach + reach ? 1.0f : weight / (reach + reach);
                                    added *= strength * ridgeHeight;
                                    if (ground < 0.6f)
                                    {
                                        added *= (ground - 0.1f) * 2.0f;
                                    }
                                    if (m_ppScratchData[x][y] < added)
                                    {
                                        m_ppData[x][y] = ground - m_ppScratchData[x][y] + added;
                                        m_ppScratchData[x][y] = added;
                                    }
                                }
                            }
                        }
                    }
                }
                else
                {
                    m_ppData[(int)point.x][(int)point.y] = 1.0f;
                }
            }
            tendril = tendrils->GetTendril(i)->GetNext();
        }
    }
}

// base to the power of exponent, roughly: the bits of a float are nearly its logarithm, and those of 1.0 are 1065353216
// (0x3F800000), which must stay as they are.  name: guess
static inline float FastPower(float base, float exponent)
{
    int bits = *reinterpret_cast<int*>(&base);
    bits = (int)((1.0f - exponent) * 1065353216.0f + bits * exponent);
    return *reinterpret_cast<float*>(&bits);
}

// Land (1.0) in the middle of the grid and sea (0.0) around it, inside a circle or a square with an uneven coast. The scratch grid
// gets how far above the coast's limit each point is.
void ASimJPHeightFieldGeneration::CreateIslandShape(unsigned int width, unsigned int height, float power, GENERATION_ISLAND_SHAPE shape)
{
    APerlinNoise coast(m_unk10);
    APerlinNoise detail(m_unk10);
    float scaleX = m_sWidth / (float)width;
    float scaleY = m_sHeight / (float)height;
    coast.InitializePerlinNoise(1, 12.0f, 0.3f, 0.0f, 0.0f, m_sWidth * 0.0005f * scaleX, m_sHeight * 0.0005f * scaleY,
                                scaleX * 2000.0f, scaleY * 2000.0f);
    detail.InitializePerlinNoise(1, 100.0f, 0.3f, 0.0f, 0.0f, m_sWidth * 0.0005f * scaleX, m_sHeight * 0.0005f * scaleY,
                                 scaleX * 2000.0f, scaleY * 2000.0f);
    float halfX = m_sWidth >> 1;
    float halfY = m_sHeight >> 1;
    float limit = halfX * 0.9f;
    float scale = 1.0f / limit;
    float x = 0.0f;
    for (int i = 0; i < m_sWidth; i++)
    {
        float* land = m_ppData[i];
        float* rise = m_ppScratchData[i];
        float distanceX = halfX > x ? halfX - x : x - halfX;
        float y = 0.0f;
        for (int j = 0; j < m_sHeight; j++)
        {
            float distance;
            if (shape == GENERATION_ISLAND_SHAPE_0)
            {
                distance = sqrt((halfY - y) * (halfY - y) + (halfX - x) * (halfX - x));
            }
            else if (shape == GENERATION_ISLAND_SHAPE_1)
            {
                float distanceY = halfY > y ? halfY - y : y - halfY;
                distance = Toshi::TMath::Max(distanceX, distanceY);
            }
            float value = 1.0f;
            if (distance < limit)
            {
                value = FastPower(distance * scale, power);
                if (value < 0.0f)
                {
                    value = 0.0f;
                }
            }
            value = (value + power * 0.033333335f) * 1.4f;
            value += coast.GetPerlinNoise(x, y);
            if (value < 0.95f)
            {
                *land = 1.0f;
            }
            else if (value >= 1.1f)
            {
                *land = 0.0f;
            }
            else
            {
                *land = detail.GetPerlinNoise(x, y) * 0.15f + value < 1.0f ? 1.0f : 0.0f;
            }
            *rise = value < 1.0f ? 1.0f - value : 0.0f;
            land++;
            rise++;
            y += 1.0f;
        }
        x += 1.0f;
    }
}

// Walks from start to end and moves both to the ends of the first stretch of land on the way: the river begins where the ground rises
// above 0.2 (or at start, if that is fixed) and ends where it falls below 0.1, unless there is land again close behind. False if
// there is none, or if it is shorter than 200.
bool ASimJPHeightFieldGeneration::GetNewRiverPositions(unsigned int width, unsigned int height, Toshi::TVector2& start,
                                                       Toshi::TVector2& end, bool fixedStart)
{
    float scaleX = m_sWidth / (float)width;
    float scaleY = m_sHeight / (float)height;
    Toshi::TVector2 direction = end - start;
    float length = direction.Magnitude();
    if (length < 30.0f)
    {
        return false;
    }
    // One point of the grid per step
    direction.Divide(length);
    direction.Multiply(1.0f / (fabs(direction.x) > fabs(direction.y) ? fabs(direction.x) : fabs(direction.y)));

    bool started = false;
    int step = 0;
    Toshi::TVector2 riverStart;
    if (fixedStart)
    {
        riverStart = start;
        step = 15;
        started = true;
    }
    for (; step < length; step++)
    {
        Toshi::TVector2 point = start + direction * step;
        if (!started)
        {
            if (m_ppData[(int)(point.x * scaleX)][(int)(point.y * scaleY)] > 0.2f)
            {
                riverStart = point;
                started = true;
            }
        }
        else if (m_ppData[(int)(point.x * scaleX)][(int)(point.y * scaleY)] < 0.1f)
        {
            bool landAhead = false;
            for (int ahead = 0; ahead < 30; ahead += 4)
            {
                Toshi::TVector2 next = point + direction * ahead;
                next.x *= scaleX;
                next.y *= scaleY;
                if (next.x >= m_sWidth || next.y >= m_sHeight)
                {
                    break;
                }
                if (m_ppData[(int)next.x][(int)next.y] > 0.5f)
                {
                    if (ahead > 0)
                    {
                        step += ahead;
                    }
                    landAhead = true;
                    break;
                }
            }
            if (landAhead != true)
            {
                Toshi::TVector2 river = point - riverStart;
                if (river.Magnitude() < 200.0f)
                {
                    return false;
                }
                start = riverStart;
                end = point;
                return true;
            }
        }
    }
    return false;
}

// Cuts the river into the land. The points of the river lie between 0 and 1 and are scaled to the grid. With "carve" its bed is
// widest near the coast and narrow in the middle of the grid, and the scratch grid gets the mark that keeps mountains away
// (DoesMountainFit); without it only the line itself is drawn.
void ASimJPHeightFieldGeneration::ConvertToHeightField(ASimJPRiverGeneration* river, bool carve, float scaleX, float scaleY)
{
    int count = river->GetNoOfPoints() - 1;
    float sizeScale = 1.0f / ((m_sHeight + m_sWidth) >> 1);
    float averageScale = (scaleY + scaleX) * 0.5f;
    float maxRadius = 14.0f * averageScale;
    float minRadius = averageScale * 5.5f;
    for (int i = 0; i < count; i++)
    {
        float x0;
        float y0;
        float x1;
        float y1;
        river->GetPoint(i, x0, y0);
        river->GetPoint(i + 1, x1, y1);
        x0 = x0 < 0.0f ? 0.0f : x0;
        y0 = y0 < 0.0f ? 0.0f : y0;
        x1 = x1 < 0.0f ? 0.0f : x1;
        y1 = y1 < 0.0f ? 0.0f : y1;
        x0 *= scaleX;
        x1 *= scaleX;
        y0 *= scaleY;
        y1 *= scaleY;
        x0 = x0 >= m_sWidth ? m_sWidth - 1 : x0;
        y0 = y0 >= m_sHeight ? m_sHeight - 1 : y0;
        x1 = x1 >= m_sWidth ? m_sWidth - 1 : x1;
        y1 = y1 >= m_sHeight ? m_sHeight - 1 : y1;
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
        float step = 1.0f / (lengthX > lengthY ? lengthX : lengthY);
        if (step > 1.0f)
        {
            step = 1.0f;
        }
        float along;
        if (carve)
        {
            for (along = 0.0f; along <= 1.0f; along += step)
            {
                float x = x1 * along + x0 * (1.0f - along);
                float y = y1 * along + (1.0f - along) * y0;
                int startX = (int)(x - maxRadius);
                int endX = (int)(x + maxRadius);
                if (startX < 0)
                {
                    startX = 0;
                }
                if (endX > m_sWidth)
                {
                    endX = m_sWidth - 1;
                }
                int startY = (int)(y - maxRadius);
                int endY = (int)(y + maxRadius);
                if (startY < 0)
                {
                    startY = 0;
                }
                // The original compares with the width here too
                if (endY > m_sWidth)
                {
                    endY = m_sWidth - 1;
                }
                int pointX = (int)x;
                int pointY = (int)y;
                for (int column = startX; column < endX; column++)
                {
                    int middleX = m_sWidth >> 1;
                    float fromMiddleX = column > middleX ? column - middleX : middleX - column;
                    float distanceX = column > pointX ? column - x : x - column;
                    for (int row = startY; row < endY; row++)
                    {
                        float fromMiddleY = row - (m_sHeight >> 1);
                        if (fromMiddleY < 0.0f)
                        {
                            fromMiddleY = -fromMiddleY;
                        }
                        float radius = (fromMiddleY + fromMiddleX) * maxRadius * sizeScale;
                        if (radius < minRadius)
                        {
                            radius = minRadius;
                        }
                        float distanceY = row - pointY;
                        if (distanceY < 0.0f)
                        {
                            distanceY = -distanceY;
                        }
                        float inside = radius - Toshi::TMath::Max(distanceX, distanceY);
                        if (inside > 0.0f)
                        {
                            float height = 1.0f - 1.0f / radius * inside;
                            height *= height;
                            if (height < m_ppData[column][row])
                            {
                                m_ppData[column][row] = Toshi::TMath::Gain(0.8f, height);
                                m_ppScratchData[column][row] = 0.65432f;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (along = 0.0f; along <= 1.0f; along += step)
            {
                int lineX = (int)(x1 * along + x0 * (1.0f - along));
                int lineY = (int)(y1 * along + (1.0f - along) * y0);
                m_ppData[lineX][lineY] = 0.5f;
                m_ppScratchData[lineX][lineY] = 1.0f;
            }
        }
    }
}

static float s_fEdgeDepth = -10.0f;     // the depth at the edge of the grid.  names: guess
static float s_fEdgeRise = 0.2f;        // how much higher the ground may be with each point further in

// Lets the sea floor fall away from the land: every point that is not above depth goes down by its distance to the nearest point
// that is (searched along the axes and the diagonals in steps of two), or by a noise if that is higher. Then the four edges of the
// grid are pulled down to the same depth.
void ASimJPHeightFieldGeneration::AddDeepOcean(unsigned int width, unsigned int height, float depth)
{
    float scale = 0.5f * (width / (float)m_sWidth + height / (float)m_sHeight);
    float slope = scale * -0.035f;
    float diagonalSlope = 1.414f * slope;
    int maxDistance = (int)(-5.33333f / slope);
    APerlinNoise noise(0);
    noise.InitializePerlinNoise(1, 256.0f, 0.2f, 0.0f, 0.0f, m_sWidth * 0.0005f, m_sHeight * 0.0005f, 2000.0f, 2000.0f);
    int x;
    int y;
    float noiseX = 0.0f;
    for (x = 0; x < m_sWidth; x++)
    {
        float* source = m_ppData[x];
        float* target = m_ppScratchData[x];
        int distance = 1;
        float noiseY = 0.0f;
        for (y = 0; y < m_sHeight; y++)
        {
            if (y == m_sHeight >> 1)
            {
                distance = 1;
            }
            if (source[y] <= depth)
            {
                // The distance changes little from one point to the next, so the search starts a bit closer than the last one ended
                distance -= 5;
                if (distance < 1)
                {
                    distance = 1;
                }
                float lowering;
                float wave;
                for (; distance <= maxDistance; distance += 2)
                {
                    bool hasBelow = y - distance > 0;
                    bool hasAbove = y + distance < m_sHeight;
                    if (hasBelow && source[y - distance] > depth)
                    {
                        lowering = distance * slope;
                        goto found;
                    }
                    if (hasAbove && source[y + distance] > depth)
                    {
                        lowering = distance * slope;
                        goto found;
                    }
                    if (x + distance < m_sWidth)
                    {
                        float* column = m_ppData[x + distance];
                        if (column[y] > depth)
                        {
                            lowering = distance * slope;
                            goto found;
                        }
                        if (hasBelow && column[y - distance] > depth)
                        {
                            lowering = distance * diagonalSlope;
                            goto found;
                        }
                        if (hasAbove && column[y + distance] > depth)
                        {
                            lowering = distance * diagonalSlope;
                            goto found;
                        }
                    }
                    if (x - distance >= 0)
                    {
                        float* column = m_ppData[x - distance];
                        if (column[y] > depth)
                        {
                            lowering = distance * slope;
                            goto found;
                        }
                        if (hasBelow && column[y - distance] > depth)
                        {
                            lowering = distance * diagonalSlope;
                            goto found;
                        }
                        if (hasAbove && column[y + distance] > depth)
                        {
                            lowering = distance * diagonalSlope;
                            goto found;
                        }
                    }
                }
                wave = 1.5f * noise.GetPerlinNoise(noiseX, noiseY) - 4.5f;
                lowering = distance * slope;
                target[y] = (lowering >= wave ? lowering : wave) + source[y];
            found:
                if (lowering >= -3.83333f)
                {
                    target[y] = lowering + source[y];
                }
                else
                {
                    wave = 1.5f * noise.GetPerlinNoise(noiseX, noiseY) - 4.5f;
                    target[y] = (wave > lowering ? wave : lowering) + source[y];
                }
            }
            else
            {
                target[y] = source[y];
            }
            noiseY += 1.0f;
        }
        noiseX += 1.0f;
    }
    SwapBuffers();

    float rise = scale * s_fEdgeRise;
    for (x = 0; x < m_sWidth; x++)
    {
        float limit = s_fEdgeDepth;
        float offset = m_ppData[x][0] - s_fEdgeDepth;
        for (y = 0; y < m_sHeight; y++)
        {
            if (m_ppData[x][y] <= limit)
            {
                break;
            }
            m_ppData[x][y] -= offset;
            limit += rise;
            offset -= rise;
            if (offset <= 0.0f)
            {
                break;
            }
        }
    }
    for (x = 0; x < m_sWidth; x++)
    {
        float limit = s_fEdgeDepth;
        float offset = m_ppData[x][m_sHeight - 1] - s_fEdgeDepth;
        for (y = m_sHeight - 1; y >= 0; y--)
        {
            if (m_ppData[x][y] <= limit)
            {
                break;
            }
            m_ppData[x][y] -= offset;
            limit += rise;
            offset -= rise;
            if (offset <= 0.0f)
            {
                break;
            }
        }
    }
    for (y = 0; y < m_sHeight; y++)
    {
        float limit = s_fEdgeDepth;
        float offset = m_ppData[0][y] - s_fEdgeDepth;
        for (x = 0; x < m_sWidth; x++)
        {
            if (m_ppData[x][y] <= limit)
            {
                break;
            }
            m_ppData[x][y] -= offset;
            limit += rise;
            offset -= rise;
            if (offset <= 0.0f)
            {
                break;
            }
        }
    }
    for (y = 0; y < m_sHeight; y++)
    {
        float limit = s_fEdgeDepth;
        float offset = m_ppData[m_sWidth - 1][y] - s_fEdgeDepth;
        for (x = m_sWidth - 1; x >= 0; x--)
        {
            if (m_ppData[x][y] <= limit)
            {
                break;
            }
            m_ppData[x][y] -= offset;
            limit += rise;
            offset -= rise;
            if (offset <= 0.0f)
            {
                break;
            }
        }
    }
}

// Gives the land its height: low along the rivers and at the coast (the scratch grid holds the distance to it), up to the height of
// the hills further away, with a noise on top.
void ASimJPHeightFieldGeneration::AddHills(unsigned int width, unsigned int height, float hillHeight, float beachHeight, float falloff,
                                           Toshi::TVector2* starts, Toshi::TVector2* ends, unsigned int count)
{
    float scaleX = m_sWidth / (float)width;
    float scaleY = m_sHeight / (float)height;
    APerlinNoise noise(m_unk10);
    noise.InitializePerlinNoise(1, 33.4f, 0.01f, 0.0f, 0.0f, m_sWidth * 0.0005f * scaleX, m_sHeight * 0.0005f * scaleY,
                                scaleX * 2000.0f, scaleY * 2000.0f);
    float halfWidth = m_sWidth >> 1;
    float hill = 0.714285f * hillHeight;
    float inverseHalfWidth = 1.0f / halfWidth;

    // The part of a river's length that a point is along it: DotProduct(river, point - start) / length squared
    Toshi::TVector2* rivers = new Toshi::TVector2[count];
    float* inverseLengths = new float[count];
    int i;
    for (i = 0; i < (int)count; i++)
    {
        rivers[i] = ends[i];
        rivers[i].Subtract(starts[i]);
        inverseLengths[i] = 1.0f / rivers[i].MagnitudeSq();
    }

    float noiseX = 0.0f;
    for (int x = 0; x < m_sWidth; x++)
    {
        float noiseY = 0.0f;
        for (int y = 0; y < m_sHeight; y++)
        {
            float land = m_ppData[x][y];
            if (land > 0.1f)
            {
                float rise = m_ppScratchData[x][y];
                Toshi::TVector2 point;
                point.x = noiseX;
                point.y = noiseY;
                float nearest = 10000000.0f;
                for (i = 0; i < (int)count; i++)
                {
                    Toshi::TVector2 offset;
                    offset.Subtract(point, starts[i]);
                    float along = (offset.x * rivers[i].x + offset.y * rivers[i].y) * inverseLengths[i];
                    if (along >= -0.1f && along <= 1.1f)
                    {
                        Toshi::TVector2 toRiver = rivers[i];
                        toRiver.Multiply(along);
                        toRiver.Add(starts[i]);
                        toRiver.Subtract(point);
                        float distance = toRiver.MagnitudeSq();
                        // Past the ends of the river its influence stops quickly
                        if (along < 0.0f)
                        {
                            distance += -100000.0f * along;
                        }
                        else if (along > 1.0f)
                        {
                            distance += (along - 1.0f) * 100000.0f;
                        }
                        if (distance < nearest)
                        {
                            nearest = distance;
                        }
                    }
                }
                if (nearest <= halfWidth * rise * (halfWidth * rise))
                {
                    rise = inverseHalfWidth * sqrt(nearest);
                }
                if (rise < 0.5f)
                {
                    rise = (rise + 0.4f) * 1.1111112f * hill;
                }
                else
                {
                    rise = hill;
                }
                if (land >= 1.0f)
                {
                    rise = rise + beachHeight + noise.GetPerlinNoise(noiseX, noiseY) * rise;
                }
                else if (land >= 0.2f)
                {
                    rise = (rise + beachHeight + noise.GetPerlinNoise(noiseX, noiseY) * rise) * land;
                }
                else
                {
                    rise = 0.0f;
                }
                m_ppData[x][y] = rise;
            }
            noiseY += 1.0f;
        }
        noiseX += 1.0f;
    }
    delete[] rivers;
    delete[] inverseLengths;
}
