// ACreatureSteer: saving.
#include "ACreatureSteer.h"
#include "ASaveData.h"

bool ACreatureSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    data.PutValue("Pos", GetPosition());
    data.PutValue("Dir", GetFacingDir());
    return true;
}
