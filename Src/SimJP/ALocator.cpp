// ALocator: a named attachment point of a model.
#include "ALocator.h"
#include "TNewDelete.h"

void ALocator::SetFlags(unsigned int flags)
{
    m_uiFlags |= flags;
}

unsigned int ALocator::GetFlags()
{
    return m_uiFlags;
}

const char* ALocator::GetName() const
{
    return m_pData->m_szName;
}
