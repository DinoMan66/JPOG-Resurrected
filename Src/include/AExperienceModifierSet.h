// AExperienceModifierSet (SimJP.exe): a set of experience modifiers.
#ifndef AEXPERIENCEMODIFIERSET_H
#define AEXPERIENCEMODIFIERSET_H
#include "AActionValues.h"

class AExperienceModifiers
{
public:
    /* 0x04 */ float m_afValues[3];
public:
    float GetValue(int index) const;
    float GetValue(AQualities::QualityTypes type) const;
    void SetValues(const float* const values);

public:
    AExperienceModifiers();
    virtual ~AExperienceModifiers();
};

class AExperienceModifierSet
{
public:
    AExperienceModifierSet(int numModifiers);
    ~AExperienceModifierSet();
    AExperienceModifierSet(int numModifiers, const float (*const values)[3]);
    int GetNumModifiers() const;
    const AExperienceModifiers* GetModifier(int index) const;
    void SetModifier(int index, const float* const values);

private:
    /* 0x00 */ AExperienceModifiers* m_pModifiers;
    /* 0x04 */ int m_iNumModifiers;
};

#endif
