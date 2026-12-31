// ASimJPHeightField: makes the ground even along a path.  In a file of its own: it calls the other functions out of line.
#define SIMJPTERRAIN_EXPORTS
#define TVECTOR_IMPLICIT_COPY
#include "ASimJPHeightField.h"

// Goes from one end to the other in one of eight directions
void ASimJPHeightField::FlattenPath(const Toshi::TVector2& from, const Toshi::TVector2& to, unsigned int unk1, unsigned int unk2)
{
    float distance = 0.0f;
    Toshi::TVector2 delta = to - from;
    delta.Normalise();
    delta.x = 0.1f < delta.x ? 1.0f : delta.x;
    delta.x = -0.1f > delta.x ? -1.0f : delta.x;
    delta.y = 0.1f < delta.y ? 1.0f : delta.y;
    delta.y = -0.1f > delta.y ? -1.0f : delta.y;
    float length;
    eTerrainDirEnum direction;
    GetDirection(from, to, delta, length, direction);
    float step;
    if (direction == 0 || direction == 2 || direction == 4 || direction == 6)
    {
        step = 1.0f;
    }
    else
    {
        step = 1.414f;
    }
    LockMultipleBuffers();
    Toshi::TVector2 position = from;
    while (distance <= length)
    {
        FlattenPathPoint(position, direction, unk1, unk2);
        position.Add(m_avDir[direction]);
        distance += step;
    }
    UnLockMultipleBuffers();
}

// Levels the ground across the path at one point: a strip perpendicular to the direction, walked outwards from the
// middle to alternate sides. The middle of the strip takes the height of the point, the last 2 * unk2 steps blend
// into the ground that is there. Diagonal strips are shorter, by 5/7.
void ASimJPHeightField::FlattenPathPoint(Toshi::TVector2 position, eTerrainDirEnum direction, unsigned int unk1, unsigned int unk2)
{
    unsigned int side = (direction + 2) & 7;
    float height = MultipleBuffersGetData((unsigned int)position.x, (unsigned int)position.y);
    if (side == 3 || side == 7 || side == 1 || side == 5)
    {
        unk1 = (unsigned int)(unk1 * 0.71428573f);
        unk2 = (unsigned int)(unk2 * 0.71428573f);
    }
    Toshi::TVector2 step = m_avDir[side];
    for (int i = 0; i < (int)unk1; i++)
    {
        unsigned int x = (unsigned int)position.x;
        unsigned int z = (unsigned int)position.y;
        if (i < (int)(unk1 - 2 * unk2))
        {
            MultipleBuffersSetData(x, z, height);
            if (side == 3 || side == 7 || side == 1 || side == 5)
            {
                MultipleBuffersSetData(x + 1, z, height);
            }
        }
        else
        {
            float blend = (float)(unk2 - (unk1 - i) / 2 + 1) / (float)(unk2 + 1);
            float blended = (1.0f - blend) * height + blend * MultipleBuffersGetData(x, z);
            MultipleBuffersSetData(x, z, blended);
            if (side == 3 || side == 7 || side == 1 || side == 5)
            {
                MultipleBuffersSetData(x + 1, z, blended);
            }
        }
        position.Add(step);
        step = m_avDir[side] * (float)(i + 2);
        step.Multiply((i & 1) ? 1.0f : -1.0f);
    }
}
