// AOptions: writes the settings; every listener is told which one changed.
#include "AOptions.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TVector.h"

void AOptions::PutOption(const char* name, const int& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(value));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const unsigned int& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(value));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const float& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(value));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const Toshi::TPCString& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(value));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const Toshi::TPWString& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(value));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const PPropertyValue& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, value);
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const Toshi::TVector2& value)
{
    PPropertyValueArray* array = new PPropertyValueArray(2);
    array->Add(PPropertyValue(value.x));
    array->Add(PPropertyValue(value.y));
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(array));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

void AOptions::PutOption(const char* name, const Toshi::TVector3& value)
{
    PPropertyValueArray* array = new PPropertyValueArray(3);
    array->Add(PPropertyValue(value.x));
    array->Add(PPropertyValue(value.y));
    array->Add(PPropertyValue(value.z));
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(array));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}

AOptions::Result AOptions::SaveOptions()
{
    return SaveOptions(-1, -1, Toshi::TCString(sm_szOptionsDir), Toshi::TCString(sm_szOptionsName));
}

void AOptions::CloseGroup()
{
    m_pCurrentProperties = m_pCurrentProperties->GetParentProperties();
}

// An existing array of the same length is overwritten in place; otherwise a new array replaces the option.
void AOptions::PutOption(const char* name, const unsigned int* values, const int& count)
{
    if (count == 0)
    {
        return;
    }
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    const PPropertyValue* value = m_pCurrentProperties->GetOptionalProperty(key, PPropertyValue::TYPE_ARRAY);
    PPropertyValueArray* array;
    if (value && (array = value->GetArray()) && count == array->Count())
    {
        for (int i = 0; i < count; i++)
        {
            (*array)[i].SetUINT32(values[i]);
        }
    }
    else
    {
        array = new PPropertyValueArray(count);
        for (int i = 0; i < count; i++)
        {
            array->Add(PPropertyValue(values[i]));
        }
        m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(array));
    }
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}
