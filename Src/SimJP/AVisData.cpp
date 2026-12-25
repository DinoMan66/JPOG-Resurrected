// AVisData: the figures of one visitor attraction.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "AVisData.h"
#include "AUnitFactoryUnitType.h"
#include "AUnit.h"
#include "TLString.h"
#include "TSystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVisData)



int AVisData::GetVisitorCapacityStep() const
{
    return m_iVisitorCapacityStep;
}

int AVisData::GetMaxVisitorCapacity() const
{
    return m_iMaxVisitorCapacity;
}

int AVisData::GetMinVisitorCapacity() const
{
    return m_iMinVisitorCapacity;
}

float AVisData::GetDegTimeRate() const
{
    return m_fDegTimeRate;
}

const Toshi::TLString& AVisData::GetAttractionName(int index) const
{
    return m_aAttractionNames[index];
}

// The names of the attraction are the texts "Unit_<type>_uname_0" to "Unit_<type>_uname_3"
void AVisData::InitialiseNames(AUnit& unit)
{
    Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TPCString typeName = unit.GetTypeInfo()->m_oTypeName;
    Toshi::TCString prefix = "Unit_" + *typeName + "_uname_";
    for (int i = 0; i < 4; i++)
    {
        char number[4];
        Toshi::TSystem::StringIntToString(i, number, 10);
        Toshi::TCString name = prefix;
        name += number;
        m_aAttractionNames[i] = locale->Get(static_cast<const char*>(name));
    }
}
