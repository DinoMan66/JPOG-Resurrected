// AFossilHuntWorldMap (SimJP.exe): loading.
#include "AFossilHuntWorldMap.h"

bool AFossilHuntWorldMap::Deserialise(const PProperties* properties)
{
    if (!AFossilHuntRegionMap::Deserialise(properties))
    {
        return false;
    }
    return true;
}
