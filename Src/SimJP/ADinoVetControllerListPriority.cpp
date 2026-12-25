// ADinoVetControllerList: how urgent a target is.
#include "ADinoVetControllerList.h"

int ADinoVetControllerList::CalculateBasePriority(const AServiceTarget* target) const
{
    if (target->IsUnitTarget())
    {
        return CalculateBasePriority(target->GetUnit(), target->GetType());
    }
    return 100;
}
