// ALocator: a named attachment point of a model.
#include "ALocator.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ALocator)

void ALocator::SetFlags(unsigned int flags)
{
    m_uiFlags |= flags;
}

unsigned int ALocator::GetFlags()
{
    return m_uiFlags;
}

bool ALocator::IsLocked() const
{
    if (m_uiFlags & 1)
    {
        return true;
    }
    return false;
}

void ALocator::SetLocked(bool locked)
{
    if (locked)
    {
        m_uiFlags |= 1;
    }
    else
    {
        m_uiFlags &= ~1;
    }
}

int ALocator::GetID() const
{
    return m_iID;
}

const char* ALocator::GetName() const
{
    return m_pData->m_szName;
}
