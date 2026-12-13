// ASafariLayingState: the state in which the player lays the safari route.
#include "AWallManager.h"
#include "ASafariLayingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASafariLayingState)

void ASafariLayingState::RemoveFlag(unsigned char flag)
{
    m_ucFlags &= ~flag;
}

void ASafariLayingState::SetFlag(unsigned char flag)
{
    m_ucFlags |= flag;
}

void ASafariLayingState::AllocateDecals()
{
}

bool ASafariLayingState::IsFlag(unsigned char flag)
{
    return (m_ucFlags & flag) == flag;
}

AWallUnitNode* ASafariLayingState::GetWall(unsigned int x, unsigned int y)
{
    return g_8500a8->GetWall(x, y, (eWallDirEnum)0, true);
}
