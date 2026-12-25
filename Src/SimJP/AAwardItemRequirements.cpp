// AAwardItem: whether every condition of the award is met.
#include "AAwardItem.h"
#include "AAwardRequirement.h"

bool AAwardItem::AreRequirementsSatisfied() const
{
    for (Toshi::TNodeList<AAwardRequirement>::Iterator it = m_oRequirements.Begin(); it != m_oRequirements.End(); ++it)
    {
        if (!it->IsSatisfied())
            return false;
    }
    return true;
}
