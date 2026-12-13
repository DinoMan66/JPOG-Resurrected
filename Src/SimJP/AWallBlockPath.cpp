// AWallBlockPath: a wall laid out on the block grid.
#include "AWallBlockPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AWallBlockPath)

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
