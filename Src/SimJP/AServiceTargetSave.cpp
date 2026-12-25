// AServiceTarget: saving and loading.
#include "AServiceTarget.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "ASteer.h"
#include "AUnit.h"

extern AUnitManager* g_84c3e0;

bool AServiceTarget::Serialise(ASaveData& data)
{
    data.PutValue("BasePriority", m_iBasePriority);
    data.PutValue("MaxModPriorities", m_iMaxModPriorities);
    data.PutValue("ModPriority", m_pfPriorityModifiers, m_iMaxModPriorities);
    data.PutValue("Flags", m_uiFlags);
    int targetType = m_eType;
    data.PutValue("TargetType", targetType);
    g_84c3e0->SerialiseUnitProxy(data, m_oUnitProxy);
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
    g_84c3e0->DeserialiseUnitProxy(data, m_oUnitProxy);
    return true;
}

Toshi::TVector3 const AServiceTarget::GetTargetPos() const
{
    if (IsUnitTarget() && IsValid())
    {
        AUnit* unit = GetUnit();
        if (unit)
        {
            return unit->GetSteer().GetPosition();
        }
    }
    return Toshi::TVector3::VEC_ZERO;
}
