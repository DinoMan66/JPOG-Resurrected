// AAnimationRepos: looking up the loaded animations.
#include "AAnimationRepos.h"
#include "TNewDelete.h"

AAnimationRepos::AAnimationRepos()
    : m_unk14(1)
{
}

bool AAnimationRepos::UnloadAllAnimations()
{
    while (!m_oAnimations.IsEmpty())
    {
        UnloadAnimation(m_oAnimations.Head()->m_uiID);
    }
    return true;
}

AAnimation* AAnimationRepos::GetAnimation(unsigned int id)
{
    for (Toshi::TNodeList<AAnimation>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_uiID == id)
        {
            return it.Get();
        }
    }
    return 0;
}

AAnimation* AAnimationRepos::GetAnimation(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<AAnimation>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}
