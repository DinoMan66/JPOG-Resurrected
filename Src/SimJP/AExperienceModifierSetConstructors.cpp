// AExperienceModifierSet: construction.
#include "AExperienceModifierSet.h"
#include "TNewDelete.h"

AExperienceModifierSet::AExperienceModifierSet(int numModifiers)
{
    m_iNumModifiers = numModifiers;
    m_pModifiers = new AExperienceModifiers[numModifiers];
}

AExperienceModifierSet::AExperienceModifierSet(int numModifiers, const float (*const values)[3])
{
    m_iNumModifiers = numModifiers;
    m_pModifiers = new AExperienceModifiers[numModifiers];
    for (int i = 0; i < m_iNumModifiers; i++)
    {
        SetModifier(i, values[i]);
    }
}

AExperienceModifierSet::~AExperienceModifierSet()
{
    delete[] m_pModifiers;
}
