// ACommonBuildingComponent: the building has been cleaned.
#include "ACommonBuildingComponent.h"
#include "AParkManager.h"
#include "AActualStaffControllerList.h"
#include "AUnitDinosaur.h"
#include "ACommonBuildingData.h"

extern AParkManager* g_850030;

void ACommonBuildingComponent::CleanBuilding()
{
    m_fCleanliness = 1.0f;
    m_uiFlags &= ~1;
    g_850030->GetCleanerControllerList()->RemoveServiceTarget(m_pOwner->m_pUnit);
}

void ACommonBuildingComponent::UnitEnteredBuilding(AUnit& unit)
{
    if (unit.GetUnitFlags() & 0x8000)
    {
        m_iPopulation++;
        if (!static_cast<ACommonBuildingData*>(GetUnitStaticData())->m_bDelayedThroughput)
        {
            m_iTotalThroughput++;
            m_iNewMonthThroughput++;
        }
    }
    else if (unit.GetUnitFlags() & 0x800)
    {
        if (static_cast<AUnitDinosaur&>(unit).IsProperDinosaur())
        {
            if (!m_ucDinosaursInside && !(m_uiFlags & 2))
            {
                StaffAnimSetAutoBlend(false);
                StaffAnimPlayCower(true);
            }
            DinosaurEntered();
        }
    }
}
