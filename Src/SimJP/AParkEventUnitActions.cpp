// AParkEventUnit: saving, loading and going to the unit.
#include "AParkEventUnit.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AUnit.h"

bool AParkEventUnit::Serialise(ASaveData& data)
{
    if (!AParkEvent::Serialise(data))
    {
        return false;
    }
    int uid = 0;
    AUnit* unit = m_oUnit->m_pUnit;
    if (unit)
    {
        uid = unit->GetUID();
    }
    data.PutValue("Unit", uid);
    return true;
}

bool AParkEventUnit::Deserialise(ASaveData& data)
{
    if (!AParkEvent::Deserialise(data))
    {
        return false;
    }
    int uid = 0;
    data.GetValue("Unit", uid);
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(uid, m_oUnit);
    m_eActionType = static_cast<ActionType>(1);
    return true;
}

void AParkEventUnit::DoAction()
{
    AUnit* unit = AUnit::GetUnitFromProxy(m_oUnit);
    if (unit)
    {
        unit->TransferControlJumpToUnit();
    }
}
