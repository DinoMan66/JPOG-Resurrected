// AAnimationState: what an animation of the state is for.
#include "AAnimationState.h"

bool AAnimationState::IsStart(unsigned int animationID) const
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_uiAnimationID == animationID)
        {
            return (it->m_uiFlags & AAnimationStateEntry::FLAG_START) ? true : false;
        }
    }
    return false;
}

bool AAnimationState::IsLoop(unsigned int animationID) const
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_uiAnimationID == animationID)
        {
            return (it->m_uiFlags & AAnimationStateEntry::FLAG_LOOP) ? true : false;
        }
    }
    return false;
}

bool AAnimationState::IsEnd(unsigned int animationID) const
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_uiAnimationID == animationID)
        {
            return (it->m_uiFlags & AAnimationStateEntry::FLAG_END) ? true : false;
        }
    }
    return false;
}

AAnimationState::~AAnimationState()
{
    while (!m_oAnimations.IsEmpty())
    {
        delete m_oAnimations.RemoveHead();
    }
}

unsigned int AAnimationState::GetNextAnimation(unsigned int animationID) const
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_uiAnimationID == animationID)
        {
            unsigned int next;
            if (it->m_uiFlags & AAnimationStateEntry::FLAG_START)
            {
                if (HasLoop())
                {
                    next = AAnimationStateEntry::FLAG_LOOP;
                }
                else
                {
                    next = AAnimationStateEntry::FLAG_END;
                }
            }
            else if (it->m_uiFlags & AAnimationStateEntry::FLAG_LOOP)
            {
                next = AAnimationStateEntry::FLAG_END;
            }
            else
            {
                return 0;
            }
            for (Toshi::TNodeList<AAnimationStateEntry>::Iterator other = m_oAnimations.Begin(); other != m_oAnimations.End(); ++other)
            {
                if (other->m_uiFlags & next)
                {
                    return other->m_uiAnimationID;
                }
            }
            break;
        }
    }
    return 0;
}

void AAnimationState::DumpAnimations() const
{
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        Toshi::TWString name(it->m_oName);
        Toshi::TWString().Format(L"  ID %i : %s\n", it->m_uiAnimationID, name.GetString(0)).Print();
    }
}
