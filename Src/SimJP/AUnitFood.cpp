// AUnitFood: food placed in the park.
#include "ACreatureSteer.h"
#include "AUnitFood.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitFood)

int AUnitFood::GetNumTraits() const
{
    return 0x33;
}

void AUnitFood::InsertOrders()
{
}

Toshi::TClass& AUnitFood::GetSteerClass() const
{
    return ACreatureSteer::m_sClass;
}
