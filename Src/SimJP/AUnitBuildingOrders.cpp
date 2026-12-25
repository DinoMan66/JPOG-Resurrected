// AUnitBuilding: the unit orders. In a file of its own, because InitialiseStatic calls StaticGetOrders out of line
// (TU-split rule, MATCHING_NOTES).
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitBuilding.h"
#include "AUnitOrders.h"
#include "TNewDelete.h"
#include "TLString.h"
#include "TSystem.h"

AUnitOrders* AUnitBuilding::ms_poUnitOrders;

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnitBuilding::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnitBuilding::GetOrders()
{
    return StaticGetOrders();
}

void __stdcall AUnitBuilding::InsertOrders()
{
    ADD_UNIT_ORDER(AUnitBuilding, Info, 0x20, 11268)
    ADD_UNIT_ORDER(AUnitBuilding, StructureSummary, 0x23, 11264)
    ADD_UNIT_ORDER(AUnitBuilding, StructureSummary, 0x43, 11264)
    ADD_UNIT_ORDER(AUnitBuilding, Maintenance, 0x22, 11270)
    ADD_UNIT_ORDER(AUnitBuilding, Maintenance, 0x42, 11270)
}
