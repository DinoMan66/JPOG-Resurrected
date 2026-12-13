// AFossilHuntWorldMap (SimJP.exe): loading.
#include "ARegisteredClasses.h"

bool AFossilHuntWorldMap::Deserialise(const PProperties* properties)
{
    if (!AFossilHuntRegionMap::Deserialise(properties))
    {
        return false;
    }
    return true;
}
