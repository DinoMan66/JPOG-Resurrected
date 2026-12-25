// AUnit: the orders that every unit has. In a file of its own, because AUnit::InsertOrders is called out
// of line (TU-split rule, MATCHING_NOTES).
#include "AUnit.h"
#include "AUnitOrders.h"
#include "TNewDelete.h"

AUnitOrders* AUnit::ms_poUnitOrders;

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnit::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        ms_poUnitOrders = new AUnitOrders;
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnit::GetOrders()
{
    return StaticGetOrders();
}
