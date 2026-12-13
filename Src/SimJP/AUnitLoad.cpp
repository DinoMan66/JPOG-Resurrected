// AUnit: loading.
#include "AUnit.h"
#include "ASaveData.h"

bool AUnit::Deserialise(ASaveData& data)
{
    data.GetValue("Flags", m_uiUnitFlags);
    data.GetValue("Selectable", m_bSelectable, m_bSelectable);
    DeserialiseSteeringObject(data);
    return true;
}
