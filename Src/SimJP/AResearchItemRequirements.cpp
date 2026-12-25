// AResearchItem: whether every condition of the research is met.
#include "AResearchItem.h"
#include "AResearchRequirement.h"

bool AResearchItem::AreRequirementsSatisfied() const
{
    for (Toshi::TNodeList<AResearchRequirement>::Iterator it = m_oRequirements.Begin(); it != m_oRequirements.End(); ++it)
    {
        if (!it->IsSatisfied())
            return false;
    }
    return true;
}
