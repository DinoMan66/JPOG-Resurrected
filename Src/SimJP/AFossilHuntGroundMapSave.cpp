// AFossilHuntGroundMap: saving the widget properties.
#include "AFossilHuntGroundMap.h"

bool AFossilHuntGroundMap::Serialise(PProperties* properties)
{
    if (!AFossilHuntRegionMap::Serialise(properties)) {
        return false;
    }
    return true;
}
