// AExperienceModifiers
#include "AExperienceModifierSet.h"

float AExperienceModifiers::GetValue(int index) const
{
    return m_afValues[index];
}

float AExperienceModifiers::GetValue(AQualities::QualityTypes type) const
{
    return m_afValues[type];
}
