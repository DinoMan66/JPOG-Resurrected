// AUnitBuilding: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AUnitBuilding.h"

AUnitBuilding* AUnitBuilding::GetMasterBuilding()
{
    if (m_eBuildingType == 1)
    {
        AUnitBuilding* linked = GetLinkedBuilding();
        if (linked)
        {
            return linked;
        }
    }
    return this;
}
