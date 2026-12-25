// AVisitorInterface: the unit orders. In a file of its own, because InitialiseStatic calls StaticGetOrders out of line
// (TU-split rule, MATCHING_NOTES).
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AVisitorInterface.h"
#include "AUnitOrders.h"
#include "TNewDelete.h"
#include "TLString.h"
#include "TSystem.h"

AUnitOrders* AVisitorInterface::ms_poUnitOrders;

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AVisitorInterface::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AVisitorInterface::GetOrders()
{
    return StaticGetOrders();
}

void __stdcall AVisitorInterface::InsertOrders()
{
    ADD_UNIT_ORDER(AVisitorInterface, Rescue, 0x22, 11308)
    ADD_UNIT_ORDER(AVisitorInterface, Rescue, 0x42, 11308)
    ADD_UNIT_ORDER(AVisitorInterface, Guestbook, 0x23, 11266)
    ADD_UNIT_ORDER(AVisitorInterface, Guestbook, 0x43, 11266)
    ADD_UNIT_ORDER(AVisitorInterface, Passport, 0x20, 11274)
}
