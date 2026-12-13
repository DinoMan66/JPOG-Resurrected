// AAwardItem: whether every condition of the award is met.
#include "AAwardItem.h"
#include "AAwardRequirement.h"

bool AAwardItem::AreRequirementsSatisfied() const
{
    for (AAwardRequirement* node = m_oRequirements.Head(); node != m_oRequirements.End(); node = node->Next())
    {
        if (!node->IsSatisfied())
            return false;
    }
    return true;
}
