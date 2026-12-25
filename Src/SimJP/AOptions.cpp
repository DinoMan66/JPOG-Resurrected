// AOptions: the player's settings.
#include "AOptions.h"
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TSystem.h"
#include "TVector.h"








// A setting is read only when it can be taken as the type asked for
bool AOptions::GetOption(const char* name, unsigned int& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_UINT32))
    {
        return false;
    }
    value = property->GetUINT32();
    return true;
}

bool AOptions::GetOption(const char* name, bool& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->CanBeType(PPropertyValue::TYPE_BOOL))
    {
        return false;
    }
    value = property->GetBoolean();
    return true;
}

bool AOptions::GetOption(const char* name, Toshi::TVector2& value)
{
    const PPropertyValue* property = m_pCurrentProperties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
    if (!property || !property->IsType(PPropertyValue::TYPE_ARRAY))
    {
        return false;
    }
    return property->GetArray()->GetTVector2(value);
}

// Writing a setting tells every listener which one changed
void AOptions::PutOption(const char* name, const bool& value)
{
    Toshi::TPCString key = Toshi::TSystem::GetCStringPool()->Get(name);
    m_pCurrentProperties->PutPropertyUnique(key, PPropertyValue(value));
    AOptionChangeEvent event(key);
    m_oOptionChangeEmitter.Throw(event);
}
