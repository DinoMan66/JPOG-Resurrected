// AUnitDinosaur: the unit orders. In a file of its own, because InitialiseStatic calls StaticGetOrders out of line
// (TU-split rule, MATCHING_NOTES).
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitDinosaur.h"
#include "AUnitOrders.h"
#include "TNewDelete.h"
#include "TLString.h"
#include "TSystem.h"

AUnitOrders* AUnitDinosaur::ms_poUnitOrders;

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnitDinosaur::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnitDinosaur::GetOrders()
{
    return StaticGetOrders();
}

void __stdcall AUnitDinosaur::InsertOrders()
{
    ADD_UNIT_ORDER(AUnitDinosaur, Orders, 0x22, 11272)
    ADD_UNIT_ORDER(AUnitDinosaur, SpeciesInfo, 0x23, 11276)
    ADD_UNIT_ORDER(AUnitDinosaur, Info, 0x20, 11268)
    ADD_UNIT_ORDER(AUnitDinosaur, Orders, 0x42, 11272)
    ADD_UNIT_ORDER(AUnitDinosaur, SpeciesInfo, 0x43, 11276)
    ADD_UNIT_ORDER(AUnitDinosaur, Move, 0x10, 11305)
    ADD_UNIT_ORDER(AUnitDinosaur, Subdue, 0x10, 11314)
    ADD_UNIT_ORDER(AUnitDinosaur, Retire, 0x10, 11310)
    ADD_UNIT_ORDER(AUnitDinosaur, Vaccinate, 0x10, 11316)
    ADD_UNIT_ORDER(AUnitDinosaur, Heal, 0x10, 11318)
    ADD_UNIT_ORDER(AUnitDinosaur, LethalGene, 0x10, 11320)
}
