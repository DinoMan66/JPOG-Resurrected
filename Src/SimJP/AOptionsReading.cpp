// AOptions: reads the settings, a value only when it can be taken as the type asked for.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AOptions.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TSystem.h"
#include "TVector.h"

bool AOptions::GetOption(const char* name, int& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_INT))
    {
        return false;
    }
    value = property->GetInteger();
    return true;
}

bool AOptions::GetOption(const char* name, float& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_FLOAT))
    {
        return false;
    }
    value = property->GetFloat();
    return true;
}

bool AOptions::GetOption(const char* name, Toshi::TPCString& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_TPCSTRING))
    {
        return false;
    }
    value = property->GetTPCString();
    return true;
}

bool AOptions::GetOption(const char* name, Toshi::TPWString& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_TPWSTRING))
    {
        return false;
    }
    value = property->GetTPWString();
    return true;
}

bool AOptions::GetOption(const char* name, Toshi::TVector3& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->IsType(PPropertyValue::TYPE_ARRAY))
    {
        return false;
    }
    return property->GetArray()->GetTVector3(value);
}

bool AOptions::GetOption(const char* name, PPropertyValue& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (property)
    {
        value = *property;
        return true;
    }
    return false;
}

bool AOptions::GetOption(const char* name, unsigned int* values, const int& count)
{
    if (count == 0)
    {
        return false;
    }
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->IsType(PPropertyValue::TYPE_ARRAY))
    {
        return false;
    }
    PPropertyValueArray* array = property->GetArray();
    for (int i = 0; i < count; i++)
    {
        values[i] = (*array)[i].GetInteger();
    }
    return true;
}

bool AOptions::GetGroup(const char* name)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_PROPS))
    {
        return false;
    }
    m_pCurrentProperties = property->GetProperties();
    return true;
}

bool AOptions::PutGroup(const char* name)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(key);
    if (property)
    {
        if (property->CanBeType(PPropertyValue::TYPE_PROPS))
        {
            m_pCurrentProperties = property->GetProperties();
            return true;
        }
        return false;
    }
    PProperties* group = new PProperties(m_pCurrentProperties);
    m_pCurrentProperties->PutProperty(key, PPropertyValue(group));
    m_pCurrentProperties = group;
    return true;
}
