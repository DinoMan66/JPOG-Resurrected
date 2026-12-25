// AUnit: loading.
#include "AUnit.h"
#include "ASaveData.h"

bool AUnit::Deserialise(ASaveData& data)
{
    DeserialiseSteeringObject(data);
    data.GetValue("Flags", m_uiUnitFlags);
    data.GetValue("Selectable", m_bSelectable, m_bSelectable);
    return true;
}
