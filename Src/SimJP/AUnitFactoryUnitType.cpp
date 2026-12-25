// AUnitFactoryUnitType: what the unit factory knows about one unit type.
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitFactoryUnitType.h"
#include "TArray.h"
#include "TCString.h"
#include "TPString.h"
#include "TSystem.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "PPropertyName.h"
#include "AUnitStaticData.h"

bool AUnitFactoryUnitType::HaveCalcTerrainFootprintObstructionData(int index)
{
    return m_abCalcFootprintData[index];
}

void AUnitFactoryUnitType::SetTerrainFootprintObstructionData(int index, ATerrainFootprintObstructionData* data)
{
    m_apFootprintData[index] = data;
    m_abCalcFootprintData[index] = true;
}

ATerrainFootprintObstructionData* AUnitFactoryUnitType::GetTerrainFootprintObstructionData(int index)
{
    return m_apFootprintData[index];
}

const AGeomTemplate& AUnitFactoryUnitType::GetCollisionTemplate() const
{
    return *m_pCollisionTemplate;
}

int AUnitFactoryUnitType::GetNumUnitStaticData() const
{
    return m_aUnitStaticData.m_count;
}

AUnitStaticData* AUnitFactoryUnitType::GetUnitStaticData(int index)
{
    return m_aUnitStaticData.m_data[index];
}

const AUnitStaticData* AUnitFactoryUnitType::GetUnitStaticData(int index) const
{
    return m_aUnitStaticData.m_data[index];
}

int AUnitFactoryUnitType::GetNumUnitsAllowed() const
{
    return m_iNumUnitsAllowed;
}

const PPropertyValue* __stdcall AUnitFactoryUnitType::GetUnitAttribute(const Toshi::TPCString& name, const PProperties* properties)
{
    return properties->GetProperty(name);
}

bool AUnitFactoryUnitType::GetUnitAttribute(int& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_INT))
    {
        out = value->GetInteger();
        return true;
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(int& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_INT))
    {
        out = value->GetInteger();
        return true;
    }
    return false;
}

bool AUnitFactoryUnitType::GetUnitAttribute(unsigned int& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_INT))
    {
        out = value->GetInteger();
        return true;
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(unsigned int& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_INT))
    {
        out = value->GetInteger();
        return true;
    }
    return false;
}

bool AUnitFactoryUnitType::GetUnitAttribute(float& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_FLOAT))
    {
        out = value->GetFloat();
        return true;
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(float& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_FLOAT))
    {
        out = value->GetFloat();
        return true;
    }
    return false;
}

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_TLSTRING))
    {
        out = value->GetTLString();
        return true;
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_TLSTRING))
    {
        out = value->GetTLString();
        return true;
    }
    return false;
}

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_TPCSTRING))
    {
        out = value->GetTPCString();
        return true;
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_TPCSTRING))
    {
        out = value->GetTPCString();
        return true;
    }
    return false;
}

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_ARRAY))
    {
        return value->GetArray()->GetTVector2(out);
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_ARRAY))
    {
        return value->GetArray()->GetTVector2(out);
    }
    return false;
}

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& section, const Toshi::TPCString& key)
{
    const PPropertyValue* value = GetUnitAttribute(section, key);
    if (value && value->CanBeType(PPropertyValue::TYPE_ARRAY))
    {
        return value->GetArray()->GetTVector3(out);
    }
    return false;
}

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value && value->CanBeType(PPropertyValue::TYPE_ARRAY))
    {
        return value->GetArray()->GetTVector3(out);
    }
    return false;
}

const PProperties* AUnitFactoryUnitType::GetSubSection(const char* name)
{
    PPropertyName propertyName(Toshi::TSystem::GetCStringPool()->Get(name));
    return GetSubSection(propertyName);
}

const PProperties* AUnitFactoryUnitType::GetSubSection(const char* name, int index)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString key;
    key.Format("%i", index);
    PPropertyName propertyName(pool->Get(name), pool->Get(key));
    return GetSubSection(propertyName);
}

const PProperties* __stdcall AUnitFactoryUnitType::GetSubSection(const PPropertyName& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    return value == 0 ? 0 : value->GetProperties();
}

int AUnitFactoryUnitType::FindUnitStaticDataIndex(const Toshi::TClass* staticDataClass)
{
    const int count = m_aUnitStaticData.m_count;
    for (int i = 0; i < count; i++)
    {
        if (m_aUnitStaticData.m_data[i]->GetClass().IsExactly(*staticDataClass))
        {
            return i;
        }
    }
    return -1;
}

int AUnitFactoryUnitType::AddUnitStaticData(AUnitStaticData* staticData)
{
    m_aUnitStaticData.Add(staticData);
    return m_aUnitStaticData.m_count - 1;
}

const PPropertyValue* AUnitFactoryUnitType::GetUnitAttribute(const Toshi::TPCString& key, const Toshi::TPCString& section)
{
    const PPropertyValue* value = m_pProperties->GetProperty(section);
    if (value != 0) {
        return value->GetProperties()->GetProperty(key);
    }
    return 0;
}
