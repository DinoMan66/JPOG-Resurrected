// AResearchItem: whether every condition of the research is met.
#include "AResearchItem.h"
#include "AResearchRequirement.h"

bool AResearchItem::AreRequirementsSatisfied() const
{
    for (AResearchRequirement* node = m_oRequirements.Head(); node != m_oRequirements.End(); node = node->Next())
    {
        if (!node->IsSatisfied())
            return false;
    }
    return true;
}
