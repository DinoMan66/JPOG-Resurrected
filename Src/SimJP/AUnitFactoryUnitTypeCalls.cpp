// AUnitFactoryUnitType: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AUnitFactoryUnitType.h"
#include "TCString.h"
#include "TPString.h"
#include "TSystem.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "PPropertyName.h"
#include "AUnitStaticData.h"

const PProperties* __stdcall AUnitFactoryUnitType::GetSubSection(const char* name, const PProperties* properties)
{
    PPropertyName propertyName(Toshi::TSystem::GetCStringPool()->Get(name));
    return GetSubSection(propertyName, properties);
}

const PProperties* __stdcall AUnitFactoryUnitType::GetSubSection(const char* name, int index, const PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString key;
    key.Format("%i", index);
    PPropertyName propertyName(pool->Get(name), pool->Get(key));
    return GetSubSection(propertyName, properties);
}
