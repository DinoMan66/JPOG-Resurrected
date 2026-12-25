// AVisitorTypeInfo: the values of a visitor type.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisitorInterface.h"
#include "AUnitFactoryUnitType.h"

bool AVisitorTypeInfo::Load(const Toshi::TPCString& name, AVisitorTypeInfo::VisitorExperienceType experienceType, const PProperties* properties)
{
    m_eExperienceType = experienceType;
    m_oTypeName = name;
    m_ucFlags = 0;
    int value = 0;
    if (AUnitFactoryUnitType::GetUnitAttribute(value, "IsMale", properties) && value > 0)
    {
        m_ucFlags |= 1;
    }
    if (AUnitFactoryUnitType::GetUnitAttribute(value, "IsVip", properties) && value > 0)
    {
        m_ucFlags |= 2;
    }
    if (AUnitFactoryUnitType::GetUnitAttribute(value, "IsSpecial", properties) && value > 0)
    {
        m_ucFlags |= 4;
    }
    return true;
}
