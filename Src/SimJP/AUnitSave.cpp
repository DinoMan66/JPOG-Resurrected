// AUnit: saving.
#include "AUnit.h"
#include "ASaveData.h"

bool AUnit::Serialise(ASaveData& data)
{
    SerialiseSteeringObject(data);
    data.PutValue("Flags", m_uiUnitFlags);
    data.PutValue("Selectable", m_bSelectable);
    return true;
}
