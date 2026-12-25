// AUnitFood: the unit orders. In a file of its own, because InitialiseStatic calls StaticGetOrders out of line
// (TU-split rule, MATCHING_NOTES).
#include "AUnitFood.h"
#include "AUnitOrders.h"
#include "TNewDelete.h"

AUnitOrders* AUnitFood::ms_poUnitOrders;

void __stdcall AUnitFood::InsertOrders()
{
}

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnitFood::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnitFood::GetOrders()
{
    return StaticGetOrders();
}
