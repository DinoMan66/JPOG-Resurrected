// AAnimatableObject: stopping animation states and moving.
#include "AAnimatableObject.h"
#include "AAnimatableObjectType.h"
#include "AMoveAnimationSet.h"

bool AAnimatableObject::StopAnimExplicit(OBJECT_ANIM_STATES state, unsigned int animationID)
{
    if (animationID == 0 || !m_pObjectType->GetState(state))
    {
        return false;
    }
    AAnimationRef* animation = GetAnimFromList(m_oAnimations, animationID);
    if (animation)
    {
        animation->m_uiFlags |= 0x10;
    }
    return true;
}

bool AAnimatableObject::StopAnimState(OBJECT_ANIM_STATES state)
{
    bool stopped = false;
    if (m_pObjectType->GetState(state))
    {
        AAnimationRef* animation = GetAnimFromList(m_oAnimations, state);
        while (animation)
        {
            animation->m_uiFlags |= 0x10;
            animation = GetNextAnimFromList(m_oAnimations, state, animation);
            stopped = true;
        }
    }
    return stopped;
}

bool AAnimatableObject::IsAnimStatePlaying(OBJECT_ANIM_STATES state, bool exact)
{
    if (!m_pObjectType->GetState(state))
    {
        return false;
    }
    AAnimationRef* animation = GetAnimFromList(m_oAnimations, state);
    if (!animation || (exact == true && !(animation->m_uiFlags & 8)))
    {
        return false;
    }
    return true;
}
