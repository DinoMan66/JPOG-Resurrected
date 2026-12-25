// AVisSafariComponent: the jeep of the ride.
#include "AVisSafariComponent.h"
#include "AUnitVehicle.h"
#include "AUnitFactoryUnitType.h"
#include "AActiveUnit.h"

Toshi::TLString AVisSafariComponent::GetUnitName()
{
    return GetJeep()->GetTypeInfo()->GetScreenName();
}

void AVisSafariComponent::Imp_UpdateControl(float deltaTime)
{
    AVisRideComponent::Imp_UpdateControl(deltaTime);
    CheckJeepState(deltaTime);
}
