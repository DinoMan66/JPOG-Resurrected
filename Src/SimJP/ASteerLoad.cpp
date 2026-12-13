// ASteer: loading.
#include "ASteer.h"
#include "ASaveData.h"

bool ASteer::Deserialise(ASaveData& data, AUnit& unit, int version)
{
    SetOwner(unit);
    data.GetValue("SpeedModifier", m_fSpeedModifier);
    return true;
}
