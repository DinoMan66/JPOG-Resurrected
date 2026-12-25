// AVisComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AVisComponent.h"
#include "AVisData.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

ACommonBuildingComponent* AVisComponent::GetCommonBuildingComponent()
{
    return const_cast<ACommonBuildingComponent*>(static_cast<const AUnitBuilding*>(GetOwnerBuilding())->GetCommonBuildingComponent());
}
