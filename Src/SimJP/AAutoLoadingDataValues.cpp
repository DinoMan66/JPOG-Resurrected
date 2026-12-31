// AAutoLoadingData: reads the values of a kind of unit.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AAutoLoadingData.h"
#include "AActiveUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"
#include "AParam.h"
#include "AParamNamedType.h"
#include "TLString.h"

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

// A variable starts at its default; the variables loaded from the unit file take the file's value where it has one.
void AAutoLoadingData::SetVariable(AParam& param, const AParamNamedType& type, const AUnit& unit, LoadType loadType)
{
    param = type.m_oDefaultParam;
    if (loadType != 1)
    {
        return;
    }
    Toshi::TCString name(type.m_oName.GetCString().GetString(0));
    switch (type.m_oDefaultParam.GetType())
    {
    case PARAM_TYPE_FLOAT:
    {
        float value = 0.0f;
        if (LoadFromIni(unit, name.GetString(0), value) == true)
        {
            param = value;
        }
        break;
    }
    case PARAM_TYPE_INT:
    {
        int value = 0;
        if (LoadFromIni(unit, name.GetString(0), value) == true)
        {
            param = value;
        }
        break;
    }
    case PARAM_TYPE_PCSTRING:
    {
        Toshi::TPCString value;
        if (LoadFromIni(unit, name.GetString(0), value) == true)
        {
            param = value;
        }
        break;
    }
    case PARAM_TYPE_LSTRING:
    {
        // The file gives the text itself, not a string ID.
        Toshi::TPCString value;
        if (LoadFromIni(unit, name.GetString(0), value) == true)
        {
            param = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(value.GetCString().GetString(0)));
        }
        break;
    }
    }
}
