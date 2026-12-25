// AFossilHuntGroundMap (SimJP.exe): loading and destruction.
#include "AFossilHuntGroundMap.h"

bool AFossilHuntGroundMap::Deserialise(const PProperties* properties)
{
    if (!AFossilHuntRegionMap::Deserialise(properties))
    {
        return false;
    }
    return true;
}

AFossilHuntGroundMap::~AFossilHuntGroundMap()
{
}
