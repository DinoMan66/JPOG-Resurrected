// AAnimationRepos: the store of the animations.
#include "AAnimationRepos.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAnimationRepos)

bool AAnimationRepos::Create(const AAnimationReposInitData& data)
{
    return true;
}

unsigned int AAnimationRepos::LoadAnimation(const Toshi::TCString& name, unsigned int setID)
{
    AAnimation* animation = GetAnimation(name);
    if (!animation)
    {
        return 0;
    }
    bool found = false;
    for (Toshi::TNodeList<AAnimationSetNode>::Iterator it = animation->m_oSets.Begin(); it != animation->m_oSets.End(); ++it)
    {
        if (setID == it->m_uiSetID)
        {
            found = true;
        }
    }
    if (!found)
    {
        AAnimationSetNode* node = new AAnimationSetNode;
        node->m_uiSetID = setID;
        animation->m_oSets.InsertTail(node);
    }
    return animation->m_uiID;
}

AAnimation* AAnimationRepos::GetAnimation(const Toshi::TCString& name, unsigned int setID)
{
    for (Toshi::TNodeList<AAnimation>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            for (Toshi::TNodeList<AAnimationSetNode>::Iterator set = it->m_oSets.Begin(); set != it->m_oSets.End(); ++set)
            {
                if (setID == set->m_uiSetID)
                {
                    return it.Get();
                }
            }
        }
    }
    return 0;
}
