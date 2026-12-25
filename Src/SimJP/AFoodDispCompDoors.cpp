// AFoodDispComp: the doors of the dispenser.
#include "AFoodDispComp.h"
#include "AUnitBuilding.h"
#include "ADoorAnimation.h"

void AFoodDispComp::SetDoorsOpen(bool open)
{
    if (m_iDoorAnimation != -1)
    {
        ADoorAnimation& door = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iDoorAnimation));
        if (open)
        {
            door.RequestDoorOpen();
        }
        else
        {
            door.StopRequestingDoorOpen();
        }
    }
}
