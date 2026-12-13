// AUnitStaff: saving and loading.
#include "AUnitStaff.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AUnitStaff::Deserialise(ASaveData& data)
{
    AVisibleUnit::Deserialise(data);
    g_84c3e0->DeserialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pDepotProxy));
    return true;
}

bool AUnitStaff::Serialise(ASaveData& data)
{
    AVisibleUnit::Serialise(data);
    g_84c3e0->SerialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pDepotProxy));
    return true;
}
