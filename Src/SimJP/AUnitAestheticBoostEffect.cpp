// AUnitAestheticBoostEffect: a temporary boost to the looks of a unit.
#include "AUnitAestheticBoostEffect.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"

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

AUnitAestheticBoostEffect* AUnitAestheticBoostEffect::LoadEffect(AUnit* unit)
{
    const PProperties* properties = unit->GetTypeInfo()->GetSubSection("AestheticEffect");
    if (properties)
    {
        return new AUnitAestheticBoostEffect(properties);
    }
    return 0;
}
