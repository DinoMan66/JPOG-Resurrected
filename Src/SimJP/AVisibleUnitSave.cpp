// AVisibleUnit: saving and loading.
#include "AActiveUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitComponent.h"
#include "ASaveData.h"

bool AVisibleUnit::Serialise(ASaveData& data)
{
    AUnit::Serialise(data);
    data.PutValue("AutoSerialiseComponents", m_bAutoSerialiseComponents);
    if (m_bAutoSerialiseComponents)
        SerialiseComponents(data);
    return true;
}

bool AVisibleUnit::Deserialise(ASaveData& data)
{
    AUnit::Deserialise(data);
    bool autoSerialiseComponents;
    data.GetValue("AutoSerialiseComponents", autoSerialiseComponents);
    if (m_bAutoSerialiseComponents)
        DeserialiseComponents(data);
    return true;
}

void AVisibleUnit::DeserialiseComponents(ASaveData& data)
{
    Toshi::TCString className;
    int count = 0;
    data.GetValue("NumComponents", count);
    for (int i = 0; i < count; i++)
    {
        data.GetValue("ClassName", className);
        AUnitComponent* component = static_cast<AUnitComponent*>(Toshi::TClass::Find(className.GetString(0), &AUnitComponent::m_sClass)->CreateObject());
        component->Initialise(*this, m_pTypeInfo->GetProperties());
        data.f4e1240(component);
        AddComponent(*component);
    }
}
