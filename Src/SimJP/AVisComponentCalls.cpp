// AVisComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AVisComponent.h"
#include "AVisData.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "ACommonBuildingComponent.h"

ACommonBuildingComponent* AVisComponent::GetCommonBuildingComponent()
{
    return const_cast<ACommonBuildingComponent*>(static_cast<const AUnitBuilding*>(GetOwnerBuilding())->GetCommonBuildingComponent());
}

void AVisComponent::Imp_UpdateControl(float deltaTime)
{
    float rate = GetVisData()->GetDegTimeRate();
    if (rate > Toshi::TMath::FLOATEPSILON)
    {
        GetOwnerBuilding()->GetCommonBuildingComponent()->AddDirtiness(rate * deltaTime);
    }
}
