// AStationarySteer: reading a saved one.
#include "AStationarySteer.h"
#include "ASaveData.h"

bool AStationarySteer::Deserialise(ASaveData& data, AUnit& unit, int version)
{
    ASteer::Deserialise(data, unit, version);
    data.GetValue("Position", m_oPosition);
    data.GetValue("Facing", m_oFacing);
    return true;
}
