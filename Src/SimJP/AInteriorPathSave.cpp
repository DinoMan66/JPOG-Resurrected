// AInteriorPath: saving and loading.
#include "AInteriorPath.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AInteriorPath::Serialise(ASaveData& data)
{
    data.PutValue("NumUsers", m_ucNumUsers);
    data.PutValue("UserSpacedTime", m_fUserSpacedTime);
    data.PutValue("CurrentQueueStop", m_fCurrentQueueStop);
    g_84c3e0->SerialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pQueueUnit));
    return true;
}

bool AInteriorPath::Deserialise(ASaveData& data)
{
    data.GetValue("NumUsers", m_ucNumUsers);
    data.GetValue("UserSpacedTime", m_fUserSpacedTime);
    data.GetValue("CurrentQueueStop", m_fCurrentQueueStop);
    g_84c3e0->DeserialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pQueueUnit));
    return true;
}
