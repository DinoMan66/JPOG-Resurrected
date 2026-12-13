// AVisShelterComponent: the part of a shelter that protects visitors.
#include "AVisShelterComponent.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisShelterComponent)

AVisitorInterface::VisitorDrive AVisShelterComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(5);
}

void AVisShelterComponent::VisitorAtBuildingEffect(AVisitorInterface* visitor)
{
}

float AVisShelterComponent::GetPathExitDelay(const AUnit& unit, int pathIndex)
{
    return 1.0f;
}

AVisShelterComponent::AVisShelterComponent()
{
}

AVisShelterComponent::~AVisShelterComponent()
{
}
