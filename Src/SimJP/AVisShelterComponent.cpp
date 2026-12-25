// AVisShelterComponent: the part of a shelter that protects visitors.
#include "AVisShelterComponent.h"
#include "TNewDelete.h"
#include "AUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVisShelterComponent)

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

// People who are not visitors calm down when they leave the shelter
void AVisShelterComponent::UnitExitedPath(AUnit& unit, int pathIndex)
{
    if (unit.IsVisitor() && !unit.IsDying() && !unit.IsUnitDead())
    {
        unit.StopPanic();
    }
}
