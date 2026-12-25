// AUnitVehicle: the unit orders. In a file of its own, because InitialiseStatic calls StaticGetOrders out of line
// (TU-split rule, MATCHING_NOTES).
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitVehicle.h"
#include "AUnitOrders.h"
#include "TNewDelete.h"
#include "TLString.h"
#include "TSystem.h"

AUnitOrders* AUnitVehicle::ms_poUnitOrders;

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnitVehicle::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnitVehicle::GetOrders()
{
    return StaticGetOrders();
}

void __stdcall AUnitVehicle::InsertOrders()
{
    ADD_UNIT_ORDER(AUnitVehicle, DriveControlOrder, 0x20, 11291)
    ADD_UNIT_ORDER(AUnitVehicle, JumpToSafariDepot, 0x23, 11295)
}
