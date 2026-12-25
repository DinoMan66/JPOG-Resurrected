// AStationarySteer: saving.
#include "AStationarySteer.h"
#include "ASaveData.h"

bool AStationarySteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    ASteer::Serialise(data, unit, version);
    data.PutValue("Position", m_oPosition);
    data.PutValue("Facing", m_oFacing);
    return true;
}
