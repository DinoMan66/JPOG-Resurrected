// ACommonBuildingComponent: a unit leaves the building (the original calls DinosaurExited out of line here).
#include "ACommonBuildingComponent.h"
#include "AUnitDinosaur.h"

void ACommonBuildingComponent::UnitExitedBuilding(AUnit& unit)
{
    if (unit.GetUnitFlags() & 0x8000)
    {
        m_iPopulation--;
        if (m_iPopulation == 0)
        {
            if ((m_uiFlags & 2) && !m_ucDinosaursInside)
            {
                StaffAnimSetAutoBlend(true);
                StaffAnimStopCower();
                m_uiFlags &= ~2;
            }
        }
    }
    else if (unit.GetUnitFlags() & 0x800)
    {
        if (static_cast<AUnitDinosaur&>(unit).IsProperDinosaur())
        {
            DinosaurExited();
            if (!(m_uiFlags & 2) && !m_ucDinosaursInside)
            {
                StaffAnimSetAutoBlend(true);
                StaffAnimStopCower();
            }
        }
    }
}