// AFoodDispComp: the door and the timing.
#include "AFoodDispComp.h"
#include "AUnitBuilding.h"
#include "ADoorAnimation.h"
#include "PPropertyValue.h"

bool AFoodDispComp::IsDoorFinishedOpening()
{
    if (m_iDoorAnimation == -1)
    {
        return true;
    }
    return static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(GetOwner())->GetBuildingAnimation(m_iDoorAnimation)).IsFinishedRaising();
}

void AFoodDispComp::SetFrequency(const PPropertyValue& value)
{
    m_fFrequency = value.GetFloat();
}
