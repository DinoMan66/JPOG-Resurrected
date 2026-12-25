// AWallBlockPath: a wall laid out on the block grid.
#include "AWallBlockPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AWallBlockPath)

const Toshi::TVector2& AWallBlockPath::GetMaxPos()
{
    return m_oMaxPos;
}

const Toshi::TVector2& AWallBlockPath::GetMinPos()
{
    return m_oMinPos;
}

float AWallBlockPath::SteepnessMultiplier()
{
    return 0.0f;
}

float AWallBlockPath::StraightLineDistance(const Toshi::TVector2& start, const Toshi::TVector2& end)
{
    return Toshi::TVector2::Distance(m_unk04, m_oGoal);
}

unsigned int AWallBlockPath::GetExits(eBlockDirEnum direction)
{
    unsigned int exits = 0;
    switch (static_cast<int>(direction))
    {
    case 0:
        exits = 1;
        break;
    case 1:
        exits = 2;
        break;
    case 2:
        exits = 4;
        break;
    case 3:
        exits = 8;
        break;
    case 4:
        exits = 0x10;
        break;
    case 5:
        exits = 0x20;
        break;
    case 6:
        exits = 0x40;
        break;
    case 7:
        exits = 0x80;
        break;
    }
    return exits;
}
