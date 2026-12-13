// AUnitAestheticBoostEffect: a temporary boost to the looks of a unit.
#include "AUnitAestheticBoostEffect.h"

bool AUnitAestheticBoostEffect::IsActive()
{
    return (m_ucFlags & 1) != 0;
}

void AUnitAestheticBoostEffect::SetActive(bool active)
{
    if (active != ((m_ucFlags & 1) != 0))
    {
        if (active)
            m_ucFlags |= 1;
        else
            m_ucFlags &= ~1;
    }
}
