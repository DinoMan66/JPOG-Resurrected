// AUnitBalloon: the orders of the balloon (StaticGetOrders calls InsertOrders out of line, TU-split rule).
#include "UnitsClasses.h"
#include "TSystem.h"

void __stdcall AUnitBalloon::InsertOrders()
{
    ADD_UNIT_ORDER(AUnitBalloon, JumpToBalloonRideDepot, 0x23, 11297)
    ADD_UNIT_ORDER(AUnitBalloon, TakePhotos, 0x20, 11322)
}
