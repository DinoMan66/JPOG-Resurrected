// AUnitVehicle: what happens when a vehicle breaks down.
#include "AUnitVehicle.h"
#include "ASafariSteer.h"

void AUnitVehicle::BreakDown()
{
    SetInactiveReason(INACTIVE_REASON_BROKEN_DOWN);
    static_cast<ASafariSteer*>(GetSteerPointer())->StopSteer();
    StartBreakDownAesthetics();
}
