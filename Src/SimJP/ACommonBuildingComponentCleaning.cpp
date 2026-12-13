// ACommonBuildingComponent: the building has been cleaned.
#include "ACommonBuildingComponent.h"
#include "AParkManager.h"
#include "AActualStaffControllerList.h"

extern AParkManager* g_850030;

void ACommonBuildingComponent::CleanBuilding()
{
    m_fCleanliness = 1.0f;
    m_uiFlags &= ~1;
    g_850030->GetCleanerControllerList()->RemoveServiceTarget(m_pOwner->m_pUnit);
}
