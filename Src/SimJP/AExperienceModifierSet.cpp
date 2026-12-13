// AExperienceModifierSet: a set of experience modifiers.
#include "AExperienceModifierSet.h"

int AExperienceModifierSet::GetNumModifiers() const
{
    return m_iNumModifiers;
}

const AExperienceModifiers* AExperienceModifierSet::GetModifier(int index) const
{
    return &m_pModifiers[index];
}

void AExperienceModifiers::SetValues(const float* const values)
{
    m_afValues[0] = values[0];
    m_afValues[1] = values[1];
    m_afValues[2] = values[2];
}

void AExperienceModifierSet::SetModifier(int index, const float* const values)
{
    m_pModifiers[index].SetValues(values);
}
