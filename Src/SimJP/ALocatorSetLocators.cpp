// ALocatorSet: construction, and moving locators between the free and the taken ones.
#include "ALocatorSet.h"
#include "TNewDelete.h"

ALocatorSet::ALocatorSet()
    : m_uiFlags(0)
{
}

ALocatorSet::~ALocatorSet()
{
}

ALocator* ALocatorSet::GetLocator(int id)
{
    for (Toshi::TNodeList<ALocator>::Iterator taken = m_oLockedLocators.Begin(); taken != m_oLockedLocators.End(); ++taken)
    {
        if (taken->GetID() == id)
        {
            return taken.Get();
        }
    }
    for (Toshi::TNodeList<ALocator>::Iterator it = m_oFreeLocators.Begin(); it != m_oFreeLocators.End(); ++it)
    {
        if (it->GetID() == id)
        {
            return it.Get();
        }
    }
    return 0;
}

bool ALocatorSet::LockLocator(ALocator& locator)
{
    if (!locator.IsLocked())
    {
        locator.SetLocked(true);
        m_oFreeLocators.Remove(&locator);
        m_oLockedLocators.InsertTail(&locator);
        return true;
    }
    return false;
}

bool ALocatorSet::AddLocator(ALocator& locator)
{
    locator.SetLocked(false);
    m_oFreeLocators.InsertTail(&locator);
    return true;
}

void ALocatorSet::ReleaseLocator(ALocator& locator)
{
    if (locator.IsLocked() == true)
    {
        locator.SetLocked(false);
        m_oLockedLocators.Remove(&locator);
        m_oFreeLocators.InsertTail(&locator);
    }
}
