// AFoodDispComp: the food data of the feeder, kept in its own unit so the callers do not inline it.
#include "AFoodDispComp.h"
#include "TNewDelete.h"

const AVisFoodData* AFoodDispComp::GetFoodDispData() const
{
    return reinterpret_cast<const AVisFoodData*>(GetUnitStaticData());
}
