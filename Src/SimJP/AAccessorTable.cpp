// AAccessorTable
#include "AUnit.h"

bool AAccessorTable::IsEmpty()
{
    if (!m_iNumAccessors)
    {
        return true;
    }
    return false;
}
