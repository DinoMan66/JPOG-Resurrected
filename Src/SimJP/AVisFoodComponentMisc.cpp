// AVisFoodComponent: starts with the default food.
#include "AVisFoodComponent.h"
#include "AVisFoodData.h"
#include "PPropertyValue.h"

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
