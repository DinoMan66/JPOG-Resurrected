// AEntertainmentSummaryDialog: shows only buildings that have a view of an enclosure.
#include "ADialogClasses.h"
#include "AUnitBuilding.h"
#include "AVisComponent.h"

bool AEntertainmentSummaryDialog::ShowBuilding(AUnitBuilding* building)
{
    if (!AStructureSummaryDialog::ShowBuilding(building))
    {
        return false;
    }
    AVisComponent* component = static_cast<AVisComponent*>(building->GetComponent(AVisComponent::m_sClass));
    if (component && component->GetEnclosureAnalyser())
    {
        return true;
    }
    return false;
}
