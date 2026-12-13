// ALocatorSet: a group of attach points, free or taken.
#include "ALocatorSet.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ALocatorSet)

Toshi::TNodeList<ALocator>& ALocatorSet::GetFreeLocatorList()
{
    return m_oFreeLocators;
}

void ALocatorSet::ClearFlags(unsigned int flags)
{
    m_uiFlags &= ~flags;
}

void ALocatorSet::SetFlags(unsigned int flags)
{
    m_uiFlags |= flags;
}

bool ALocatorSet::AreAnyLocatorsLocked()
{
    if (m_oLockedLocators.Count() > 0)
    {
        return true;
    }
    return false;
}

ALocator* ALocatorSet::GetFreeLocator()
{
    if (m_oFreeLocators.Count() > 0)
    {
        return m_oFreeLocators.Head();
    }
    return 0;
}

int ALocatorSet::GetNumFreeLocators()
{
    return m_oFreeLocators.Count();
}

int ALocatorSet::GetNumLocators()
{
    return m_oLockedLocators.Count() + m_oFreeLocators.Count();
}

bool ALocatorSet::GetFlags(unsigned int flags)
{
    if ((m_uiFlags & flags) == flags)
    {
        return true;
    }
    return false;
}
