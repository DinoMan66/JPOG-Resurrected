// AUnitAestheticBoostEffect: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitAestheticBoostEffect.h"
#include "AUnitFactoryUnitType.h"

AUnitAestheticBoostEffect::AUnitAestheticBoostEffect(const PProperties* properties)
{
    m_fAestheticBoost = 0.0f;
    m_fMonthlyCost = 0.0f;
    m_ucFlags = 0;
    int startOn = 0;
    int applyAtEntrance = 0;
    AUnitFactoryUnitType::GetUnitAttribute(m_fAestheticBoost, "AestheticBoost", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fMonthlyCost, "MonthlyCost", properties);
    AUnitFactoryUnitType::GetUnitAttribute(startOn, "StartOn", properties);
    AUnitFactoryUnitType::GetUnitAttribute(applyAtEntrance, "ApplyAtEntrance", properties);
    if (startOn)
    {
        m_ucFlags |= 1;
    }
    if (applyAtEntrance)
    {
        m_ucFlags |= 2;
    }
}
