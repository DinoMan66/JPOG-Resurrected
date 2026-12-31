// AAnimationStateEntry: one animation of a state. In a file of its own: AAnimationState::AddAnimation calls it out of line.
#include "AAnimationState.h"

AAnimationStateEntry::AAnimationStateEntry(const Toshi::TCString& name)
    : m_uiFlags(0)
{
    m_oName = static_cast<const char*>(name);
}

void AAnimationStateEntry::SetFlag(int flag, bool enable)
{
    if (enable)
    {
        m_uiFlags |= 1 << flag;
    }
    else
    {
        m_uiFlags &= ~(1 << flag);
    }
}
