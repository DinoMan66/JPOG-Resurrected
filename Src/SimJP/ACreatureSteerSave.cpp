// ACreatureSteer: saving.
#include "ACreatureSteer.h"
#include "ASaveData.h"

bool ACreatureSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    data.PutValue("Pos", GetPosition());
    data.PutValue("Dir", GetFacingDir());
    return true;
}

bool ACreatureSteer::Deserialise(ASaveData& data, AUnit& unit, int lod)
{
    Toshi::TVector3 position;
    Toshi::TVector3 facing;
    data.GetValue("Pos", position);
    data.GetValue("Dir", facing);
    ASteer::Create(position, unit, lod);
    Imp_SetFacing(facing);
    return true;
}
