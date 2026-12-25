// ARangerControllerList: how urgent a target is.
#include "AParkManager.h"

int ARangerControllerList::CalculateBasePriority(const AServiceTarget* target) const
{
    if (target->IsUnitTarget())
    {
        return CalculateBasePriority(target->GetUnit(), target->GetType());
    }
    return 100;
}
