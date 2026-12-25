// AAccessorTable
#include "AUnit.h"

bool AAccessorTable::IsEmpty()
{
    if (!m_oAccessors.Count())
    {
        return true;
    }
    return false;
}
