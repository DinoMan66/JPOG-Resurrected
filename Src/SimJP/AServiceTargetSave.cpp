// AServiceTarget: saving and loading.
#include "AServiceTarget.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AServiceTarget::Serialise(ASaveData& data)
{
    data.PutValue("BasePriority", m_iBasePriority);
    data.PutValue("MaxModPriorities", m_iMaxModPriorities);
    data.PutValue("ModPriority", m_pfPriorityModifiers, m_iMaxModPriorities);
    data.PutValue("Flags", m_uiFlags);
    int targetType = m_eType;
    data.PutValue("TargetType", targetType);
    g_84c3e0->SerialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pUnitProxy));
    return true;
}

bool AServiceTarget::Deserialise(ASaveData& data)
{
    data.GetValue("BasePriority", m_iBasePriority);
    int maxModPriorities;
    data.GetValue("MaxModPriorities", maxModPriorities);
    SetNumModPriorities(maxModPriorities);
    data.GetValue("ModPriority", m_pfPriorityModifiers, m_iMaxModPriorities);
    data.GetValue("Flags", m_uiFlags);
    int targetType;
    data.GetValue("TargetType", targetType);
    m_eType = static_cast<TargetType>(targetType);
    g_84c3e0->DeserialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pUnitProxy));
    return true;
}
