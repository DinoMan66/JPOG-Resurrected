// AHelipadEntranceComponent: loading.
#include "AComponentClasses.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AHelipadEntranceComponent::Deserialise(ASaveData& data)
{
    AParkEntranceComponent::Deserialise(data);
    g_84c3e0->DeserialiseUnitProxy(data, m_oHelicopter);
    return true;
}
