// The research requirements that hold a list: whether they are satisfied.
#include "AResearchListRequirements.h"
#include "AParkManager.h"
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "AUnitFactoryUnitType.h"

bool AResearchItemRequirement::IsSatisfied()
{
    AResearchManager* researchManager = AParkManager::GetResearchManager();
    for (int i = 0; i < m_aItems.Count(); i++)
    {
        if (m_aItems[i]->GetList() == &researchManager->GetCompletedItems())
        {
            return true;
        }
    }
    return false;
}

bool AResearchUnitInParkRequirement::IsSatisfied()
{
    for (int i = 0; i < m_aUnitTypes.Count(); i++)
    {
        if (m_aUnitTypes[i]->GetNumUnits() > 0)
        {
            return true;
        }
    }
    return false;
}
