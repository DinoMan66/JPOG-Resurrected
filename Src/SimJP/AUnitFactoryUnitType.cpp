// AUnitFactoryUnitType: what the unit factory knows about one unit type.
#include "AUnitFactoryUnitType.h"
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

const PProperties* AUnitFactoryUnitType::GetProperties()
{
    return m_pProperties;
}

const ASteerTraits* AUnitFactoryUnitType::GetSteerTraits() const
{
    return m_pSteerTraits;
}

int AUnitFactoryUnitType::GetNumUnitStaticData() const
{
    return m_iNumUnitStaticData;
}

AUnitStaticData* AUnitFactoryUnitType::GetUnitStaticData(int index)
{
    return m_apUnitStaticData[index];
}

const AUnitStaticData* AUnitFactoryUnitType::GetUnitStaticData(int index) const
{
    return m_apUnitStaticData[index];
}

bool AUnitFactoryUnitType::BeenSelected()
{
    return m_bBeenSelected;
}

void AUnitFactoryUnitType::SetSelectedFlag()
{
    m_bBeenSelected = true;
}

void AUnitFactoryUnitType::ClearSelectedFlag()
{
    m_bBeenSelected = false;
}

int AUnitFactoryUnitType::GetNumUnitsAllowed() const
{
    return m_iNumUnitsAllowed;
}

void AUnitFactoryUnitType::DecrUnitCount()
{
    m_uiNumUnits--;
}

void AUnitFactoryUnitType::IncrUnitCount()
{
    m_uiNumUnits++;
}

unsigned int AUnitFactoryUnitType::GetNumUnits() const
{
    return m_uiNumUnits;
}

const Toshi::TClass* AUnitFactoryUnitType::GetTClass() const
{
    return m_pClass;
}

const Toshi::TLString& AUnitFactoryUnitType::GetScreenName() const
{
    return m_oScreenName;
}

const Toshi::TPCString& AUnitFactoryUnitType::GetTypeName() const
{
    return m_oTypeName;
}

const char* AUnitFactoryUnitType::GetName() const
{
    return m_oTypeName.GetCString().GetString(0);
}

const PPropertyValue* AUnitFactoryUnitType::GetUnitAttribute(const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(pool->Get(section), pool->Get(key));
}

const PPropertyValue* __stdcall AUnitFactoryUnitType::GetUnitAttribute(const Toshi::TPCString& name, const PProperties* properties)
{
    return properties->GetProperty(name);
}

const PPropertyValue* __stdcall AUnitFactoryUnitType::GetUnitAttribute(const char* name, const PProperties* properties)
{
    return GetUnitAttribute(Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(int& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(int& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(unsigned int& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(unsigned int& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(float& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(float& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TLString& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TLString& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TPCString& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TPCString& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector2& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector2& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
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

bool AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector3& out, const char* section, const char* key)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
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

bool __stdcall AUnitFactoryUnitType::GetUnitAttribute(Toshi::TVector3& out, const char* name, const PProperties* properties)
{
    return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
}

const PProperties* AUnitFactoryUnitType::GetSubSection(const char* name)
{
    PPropertyName propertyName(Toshi::TSystem::GetCStringPool()->Get(name));
    return GetSubSection(propertyName);
}

const PProperties* __stdcall AUnitFactoryUnitType::GetSubSection(const char* name, const PProperties* properties)
{
    PPropertyName propertyName(Toshi::TSystem::GetCStringPool()->Get(name));
    return GetSubSection(propertyName, properties);
}

const PProperties* AUnitFactoryUnitType::GetSubSection(const char* name, int index)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString key;
    key.Format("%i", index);
    PPropertyName propertyName(pool->Get(name), pool->Get(key));
    return GetSubSection(propertyName);
}

const PProperties* __stdcall AUnitFactoryUnitType::GetSubSection(const char* name, int index, const PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString key;
    key.Format("%i", index);
    PPropertyName propertyName(pool->Get(name), pool->Get(key));
    return GetSubSection(propertyName, properties);
}

const PProperties* __stdcall AUnitFactoryUnitType::GetSubSection(const PPropertyName& name, const PProperties* properties)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value)
    {
        return value->GetProperties();
    }
    return 0;
}

int AUnitFactoryUnitType::FindUnitStaticDataIndex(const Toshi::TClass* staticDataClass)
{
    const int count = m_iNumUnitStaticData;
    for (int i = 0; i < count; i++)
    {
        if (m_apUnitStaticData[i]->GetClass().IsExactly(*staticDataClass))
        {
            return i;
        }
    }
    return -1;
}
