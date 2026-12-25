// AUnitStaff: saving and loading.
#include "AUnitStaff.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AUnitStaff::Deserialise(ASaveData& data)
{
    AVisibleUnit::Deserialise(data);
    g_84c3e0->DeserialiseUnitProxy(data, m_oDepotProxy);
    return true;
}

bool AUnitStaff::Serialise(ASaveData& data)
{
    AVisibleUnit::Serialise(data);
    g_84c3e0->SerialiseUnitProxy(data, m_oDepotProxy);
    return true;
}
