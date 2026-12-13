// AMiniSafariState: the safari mini game.
#include "AMiniSafariState.h"
#include "AUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniSafariState)

bool AMiniSafariState::IsFlagged(const unsigned short& flag)
{
    return (m_usFlags & flag) != 0;
}

void AMiniSafariState::SetFlag(const unsigned short& flag, bool enable)
{
    if (enable)
    {
        m_usFlags |= flag;
    }
    else
    {
        m_usFlags &= ~flag;
    }
}

bool AMiniSafariState::IsValidTarget(AUnit* unit) const
{
    if (unit->GetUnitFlags() & 0x800)
    {
        return true;
    }
    return false;
}

void AMiniSafariState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
}
