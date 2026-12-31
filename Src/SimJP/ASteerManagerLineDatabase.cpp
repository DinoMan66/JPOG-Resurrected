// ASteerManager::ComputeLineDatabase (apart from the functions of ASteerLine, which the original calls: TU-split rule).
#include "ASteerManager.h"

// Values of the passability map: from PASSABILITY_BLOCKED on a square is an obstacle, a row of PASSABILITY_FENCE is a thin
// one. names: guess
enum
{
    PASSABILITY_FENCE = 0xfd,
    PASSABILITY_BLOCKED = 0xfe
};

// Collects the lines around the obstacles of a region: first those along the rows of the map, then those along its columns.
void ASteerManager::ComputeLineDatabase(ASteerLine lines[], unsigned int layer, int startX, int startZ, int endX, int endZ, int& numLines,
                                        int& numRowLines, int& numColumnLines)
{
    numLines = 0;
    numRowLines = 0;
    numColumnLines = 0;
    int x;
    int z;

    // fences along the rows
    for (z = startZ; z < endZ; z++)
    {
        bool open = false;
        for (x = startX - 1; x < endX + 1; x++)
        {
            int passability = m_apucPassability[layer][x + z * m_iPassabilityWidth];
            if (passability == PASSABILITY_FENCE)
            {
                if (open)
                {
                    lines[numLines].m_oEnd.x = (x + 0.5f) * m_fLandScale;
                    lines[numLines].m_oEnd.y = (z + 0.5f) * m_fLandScale;
                    lines[numLines].m_unk10 = false;
                }
                else
                {
                    if (x <= 0 || m_apucPassability[layer][x - 1 + z * m_iPassabilityWidth] >= PASSABILITY_BLOCKED)
                    {
                        ASteerLine::f492f60(&lines[numLines], x, z, m_fLandScale);
                    }
                    else
                    {
                        ASteerLine::f492fc0(&lines[numLines], x, z, m_fLandScale);
                    }
                    open = true;
                }
            }
            else if (open)
            {
                if (passability >= PASSABILITY_BLOCKED)
                {
                    lines[numLines].m_oEnd.x += 0.5f * m_fLandScale;
                }
                numLines++;
                open = false;
            }
        }
        if (open)
        {
            numLines++;
        }
    }

    // the sides of the obstacles along the rows
    for (z = startZ - 1; z < endZ; z++)
    {
        bool open = false;
        for (x = startX; x < endX; x++)
        {
            int passability = m_apucPassability[layer][x + z * m_iPassabilityWidth];
            int nextPassability = GetClampedPassability(layer, x, z + 1);
            if ((passability >= PASSABILITY_BLOCKED) ^ (nextPassability >= PASSABILITY_BLOCKED))
            {
                if (open)
                {
                    lines[numLines].m_oEnd.x = (x + 1.0f) * m_fLandScale;
                    lines[numLines].m_oEnd.y = (z + 1.0f) * m_fLandScale;
                }
                else
                {
                    ASteerLine::f492ff0(&lines[numLines], x, z, m_fLandScale);
                    open = true;
                }
            }
            else if (open)
            {
                numLines++;
                open = false;
            }
        }
        if (open)
        {
            numLines++;
        }
    }
    numRowLines = numLines;

    // fences along the columns
    for (x = startX; x < endX; x++)
    {
        bool open = false;
        for (z = startZ - 1; z < endZ + 1; z++)
        {
            int passability = m_apucPassability[layer][x + z * m_iPassabilityWidth];
            if (passability == PASSABILITY_FENCE)
            {
                if (open)
                {
                    lines[numLines].m_oEnd.x = (x + 0.5f) * m_fLandScale;
                    lines[numLines].m_oEnd.y = (z + 0.5f) * m_fLandScale;
                    lines[numLines].m_unk10 = false;
                }
                else
                {
                    if (z <= 0 || m_apucPassability[layer][x + (z - 1) * m_iPassabilityWidth] >= PASSABILITY_BLOCKED)
                    {
                        ASteerLine::f492f90(&lines[numLines], x, z, m_fLandScale);
                    }
                    else
                    {
                        ASteerLine::f492fc0(&lines[numLines], x, z, m_fLandScale);
                    }
                    open = true;
                }
            }
            else if (open)
            {
                if (passability >= PASSABILITY_BLOCKED)
                {
                    lines[numLines].m_oEnd.y += 0.5f * m_fLandScale;
                }
                numLines++;
                open = false;
            }
        }
        if (open)
        {
            numLines++;
        }
    }

    // the sides of the obstacles along the columns
    for (x = startX - 1; x < endX; x++)
    {
        bool open = false;
        for (z = startZ; z < endZ; z++)
        {
            int passability = m_apucPassability[layer][x + z * m_iPassabilityWidth];
            int nextPassability = GetClampedPassability(layer, x + 1, z);
            if ((passability >= PASSABILITY_BLOCKED) ^ (nextPassability >= PASSABILITY_BLOCKED))
            {
                if (open)
                {
                    lines[numLines].m_oEnd.x = (x + 1.0f) * m_fLandScale;
                    lines[numLines].m_oEnd.y = (z + 1.0f) * m_fLandScale;
                }
                else
                {
                    ASteerLine::f493040(&lines[numLines], x, z, m_fLandScale);
                    open = true;
                }
            }
            else if (open)
            {
                numLines++;
                open = false;
            }
        }
        if (open)
        {
            numLines++;
        }
    }
    numColumnLines = numLines - numRowLines;
}
