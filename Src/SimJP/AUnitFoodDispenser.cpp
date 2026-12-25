// AUnitFood: remembers the dispenser that it came from.
#include "AUnitFood.h"

void AUnitFood::SetDispenserOwner(AUnit* owner)
{
    m_pDispenserOwner = owner->m_oProxy;
}
