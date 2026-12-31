// AAnimationState: looking up its animations.
#include "AAnimationState.h"
#include "AAnimBreakpoint.h"
#include "TNewDelete.h"

unsigned int AAnimationState::GetAnimationID(const Toshi::TCString& name) const
{
    if (m_oAnimations.Count() == 0)
    {
        return 0;
    }
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            return it->m_uiAnimationID;
        }
    }
    return 0;
}

const char* AAnimationState::GetAnimName(unsigned int animationID) const
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        if (it->m_uiAnimationID == animationID)
        {
            return it->m_oName.GetString(0);
        }
    }
    return 0;
}

void AAnimationState::RemoveAllAnimBreakpoints()
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        it->m_oBreakpoints.DeleteAll();
    }
}
