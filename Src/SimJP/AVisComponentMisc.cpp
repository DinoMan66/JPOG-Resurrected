// AVisComponent: the fee of a visit.
#include "AVisComponent.h"
#include "ACommonBuildingComponent.h"
#include "AUnitBuilding.h"
#include "AVisitorInterface.h"
#include "AVisData.h"

void AVisComponent::ChargeFee(AVisitorInterface& visitor)
{
    int payment = visitor.m_uiExpectedPayment;
    GetOwnerBuilding()->GetCommonBuildingComponent()->ObtainProfitFromVisitor(payment, m_iVisitorCost, visitor);
}

void AVisComponent::AddVisitorDirtiness()
{
    float rate = static_cast<AVisData*>(GetUnitStaticData())->GetDegVisitorRate();
    GetOwnerBuilding()->GetCommonBuildingComponent()->AddDirtiness(rate);
}
