// AAnimationState: one state of a unit's animation set.
#include "AAnimationState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAnimationState)

unsigned int AAnimationState::GetStateID() const
{
    return m_uiStateID;
}

bool AAnimationState::HasMultipleEnds() const
{
    if (m_uiFlags & 8)
    {
        return true;
    }
    return false;
}

bool AAnimationState::HasEnd() const
{
    if (m_uiFlags & 4)
    {
        return true;
    }
    return false;
}

bool AAnimationState::HasLoop() const
{
    if (m_uiFlags & 2)
    {
        return true;
    }
    return false;
}

bool AAnimationState::HasStart() const
{
    if (m_uiFlags & 1)
    {
        return true;
    }
    return false;
}

bool AAnimationState::IsModifier() const
{
    if (m_uiFlags & 0x10)
    {
        return true;
    }
    return false;
}

bool AAnimationState::WillBlend(OBJECT_MOVEMENT_STATES movement, OBJECT_POSTURE_STATES posture, OBJECT_DAMAGE_STATES damage) const
{
    return true;
}

void AAnimationState::SetFlag(AAnimationState::FLAGS flag, bool enable)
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

unsigned int AAnimationState::GetFirstAnimationID() const
{
    if (!m_oAnimations.IsEmpty())
        return m_oAnimations.Head()->m_uiAnimationID;
    return 0;
}

unsigned int AAnimationState::GetLastAnimationID() const
{
    if (!m_oAnimations.IsEmpty())
        return m_oAnimations.Tail()->m_uiAnimationID;
    return 0;
}

bool AAnimationState::GetFlag(AAnimationState::FLAGS flag) const
{
    if (m_uiFlags & (1 << flag))
    {
        return true;
    }
    return false;
}
