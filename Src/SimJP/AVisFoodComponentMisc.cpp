// AVisFoodComponent: starts with the default food.
#include "AVisFoodComponent.h"
#include "AVisFoodData.h"
#include "PPropertyValue.h"
#include "ACommonBuildingComponent.h"

void AVisFoodComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisComponent::Initialise(unit, properties);
    m_iCurrentFoodType = 0;
    UpdateFoodType();
}

void AVisFoodComponent::CanModifyFoodType(bool& canDecrease, bool& canIncrease)
{
    canDecrease = m_iCurrentFoodType > 0;
    canIncrease = m_iCurrentFoodType < ((const AVisFoodData*)GetUnitStaticData())->m_iNumTypes - 1;
}

// One step up for a value of 0 or more, one step down for a negative one
void AVisFoodComponent::ModifyFoodType(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        m_iCurrentFoodType++;
        m_iVisitorCost = ((const AVisFoodData*)static_cast<const AVisFoodComponent*>(this)->GetUnitStaticData())->GetFoodTypeCost(m_iCurrentFoodType);
    }
    else
    {
        m_iCurrentFoodType--;
        m_iVisitorCost = ((const AVisFoodData*)static_cast<const AVisFoodComponent*>(this)->GetUnitStaticData())->GetFoodTypeCost(m_iCurrentFoodType);
    }
}

// Visitors run from a kiosk with dinosaurs inside; the others pay and like the food more with the bonus of their type
void AVisFoodComponent::UnitExitedPath(AUnit& unit, int path)
{
    if (unit.IsDying() || !unit.IsVisitor())
    {
        return;
    }
    AVisitorInterface& visitor = static_cast<AVisitorInterface&>(unit);
    if (GetCommonBuildingComponent()->IsDinosaurInside())
    {
        visitor.SetToRunMode(static_cast<AActiveUnit::SetModeType>(1), 1.0f);
        return;
    }
    ChargeFee(visitor);
    AddVisitorDirtiness();
    int experienceType = visitor.GetVisitorTypeInfo().m_eExperienceType;
    float weight = m_iBonusState != 3 ? (m_iBonusState == experienceType ? 2.0f : 1.0f) : 1.0f;
    float satisfaction = visitor.VisitorAcceptsDriveBuildingAttraction(*this, static_cast<AVisitorInterface::VisitorDrive>(0), weight);
    GetCommonBuildingComponent()->AddSatChange(satisfaction);
}
