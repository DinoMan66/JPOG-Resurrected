// ACreatureSteer functions that call other ACreatureSteer functions out of line.
#include "ACreatureSteer.h"

float ACreatureSteer::Imp_GetCollisionRadius()
{
    return GetRadius();
}
