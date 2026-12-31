// AUnitComponent: small functions.
#include "AUnitComponent.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitStaticData.h"

bool AUnitComponent::IsFull() const
{
    int capacity = GetCapacity();
    int population = GetPopulation();
    if (!capacity)
    {
        return false;
    }
    return population >= capacity;
}

// The data of a component is shared by all units of a type: the first unit loads it
void AUnitComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    SetOwner(unit);
    const Toshi::TClass* dataClass = GetStaticDataClass();
    if (dataClass == 0)
    {
        return;
    }
    m_iStaticDataIndex = m_pOwner->m_pUnit->GetTypeInfo()->FindUnitStaticDataIndex(dataClass);
    if (m_iStaticDataIndex == -1)
    {
        AUnitStaticData* data = static_cast<AUnitStaticData*>(dataClass->CreateObject());
        data->Initialise(properties);
        Toshi::TArray<AUnitStaticData*>& staticData = m_pOwner->m_pUnit->GetTypeInfo()->m_aUnitStaticData;
        staticData.Add(data);
        m_iStaticDataIndex = staticData.Count() - 1;
    }
}
