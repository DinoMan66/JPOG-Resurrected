// AAnimationRepos: unloading animations.
#include "AAnimationRepos.h"
#include "TNewDelete.h"

bool AAnimationRepos::UnloadAnimation(unsigned int id)
{
    for (Toshi::TNodeList<AAnimation>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_uiID == id)
        {
            AAnimation* animation = it.operator->();
            animation->m_oSets.DeleteAll();
            m_oAnimations.Remove(animation);
            delete animation;
            return true;
        }
    }
    return false;
}

bool AAnimationRepos::UnloadAnimationSet(unsigned int setID)
{
    for (Toshi::TNodeList<AAnimation>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        AAnimation* animation = it.operator->();
        for (Toshi::TNodeList<AAnimationSetNode>::Iterator set = animation->m_oSets.Begin(); set != animation->m_oSets.End(); ++set)
        {
            if (set->m_uiSetID == setID)
            {
                AAnimationSetNode* node = set.operator->();
                animation->m_oSets.Remove(node);
                delete node;
            }
        }
        if (animation->m_oSets.IsEmpty() == true)
        {
            m_oAnimations.Remove(animation);
            delete animation;
        }
    }
    return false;
}
