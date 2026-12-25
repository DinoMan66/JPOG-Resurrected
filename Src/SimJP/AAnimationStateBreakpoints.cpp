// AAnimationState: the breakpoints of its animations.
#include "AAnimationState.h"
#include "AAnimBreakpoint.h"
#include "TNewDelete.h"

Toshi::TNodeList<AAnimBreakpoint>* AAnimationState::GetAnimBreakpoints(unsigned int animationID)
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        if (it->m_uiAnimationID == animationID)
        {
            if (it->m_oBreakpoints.IsEmpty() == true)
            {
                return 0;
            }
            return &it->m_oBreakpoints;
        }
    }
    return 0;
}

// Keeps the breakpoints sorted by time; a second one of the same type at the same time is dropped
bool AAnimationState::AddAnimBreakpoint(const Toshi::TCString& name, AAnimBreakpoint* breakpoint)
{
    bool isBefore = false;
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            Toshi::TNodeList<AAnimBreakpoint>::Iterator position = it->m_oBreakpoints.Begin();
            for (; position != Toshi::TNodeList<AAnimBreakpoint>::Iterator(it->m_oBreakpoints.End()); ++position)
            {
                if (position->m_fTime == breakpoint->m_fTime && position->m_ucType == breakpoint->m_ucType)
                {
                    return true;
                }
                if (position->m_fTime > breakpoint->m_fTime)
                {
                    isBefore = true;
                    break;
                }
            }
            AAnimBreakpoint* copy = new AAnimBreakpoint(*breakpoint);
            if (isBefore == true)
            {
                it->m_oBreakpoints.InsertBefore(position.Get(), copy);
            }
            else
            {
                it->m_oBreakpoints.InsertTail(copy);
            }
            return true;
        }
    }
    return false;
}
