// AUnitBuilding: the type and the helipads of a building.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitBuilding.h"
#include "AAnimatableObject.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AUnitFactoryUnitType.h"

void AUnitBuilding::SetBuildingData(const PProperties* properties)
{
    m_eBuildingType = static_cast<BuildingType>(0);
    Toshi::TPCString value;
    if (AUnitFactoryUnitType::GetUnitAttribute(value, "BuildingType", properties))
    {
        if (value->CompareNoCase("slave", -1) == 0)
        {
            m_eBuildingType = static_cast<BuildingType>(1);
        }
    }
    ALocatorSet* locators = GetAnimatableObject()->GetLocatorSet();
    Toshi::TCString name;
    for (int i = 0; i < 2; i++)
    {
        name.Format("HelipadLocator%i", i + 1);
        if (AUnitFactoryUnitType::GetUnitAttribute(value, name.GetString(0), properties))
        {
            ALocator* locator = locators->GetLocator(*value);
            if (locator)
            {
                m_aiHelipadLocators[i] = locator->GetID();
            }
        }
    }
    if (AUnitFactoryUnitType::GetUnitAttribute(value, "HelipadLocator2", properties))
    {
        ALocator* locator = locators->GetLocator(*value);
        if (locator)
        {
            m_aiHelipadLocators[1] = locator->GetID();
        }
    }
}
