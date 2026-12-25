// AAutoLoadingData: reads the values of a kind of unit.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AAutoLoadingData.h"
#include "AActiveUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

bool AAutoLoadingData::LoadFromIni(const AUnit& unit, const char* name, Toshi::TPCString& value)
{
    AUnitFactoryUnitType* unitType = unit.GetTypeInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString key = pool->Get(name);
    Toshi::TPCString section = pool->Get("UnitSpecific");
    return unitType->GetUnitAttribute(value, key, section);
}

bool AAutoLoadingData::LoadFromIni(const AUnit& unit, const char* name, float& value)
{
    AUnitFactoryUnitType* unitType = unit.GetTypeInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString key = pool->Get(name);
    Toshi::TPCString section = pool->Get("UnitSpecific");
    return unitType->GetUnitAttribute(value, key, section);
}

bool AAutoLoadingData::LoadFromIni(const AUnit& unit, const char* name, int& value)
{
    AUnitFactoryUnitType* unitType = unit.GetTypeInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString key = pool->Get(name);
    Toshi::TPCString section = pool->Get("UnitSpecific");
    return unitType->GetUnitAttribute(value, key, section);
}
