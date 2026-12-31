// ABuildingAnimation: the animation runs on the owner's model.
#include "ABuildingAnimation.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"

ALocator* ABuildingAnimation::GetLocator()
{
    return GetOwnerBuilding().m_pAnimatableObject->GetLocatorSet()->GetLocator(GetLocatorID());
}

void ABuildingAnimation::Create(AUnitBuilding& building, int index, const PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sLocator = pool->Get("Locator");
    Toshi::TPCString locatorName;
    if (AUnitFactoryUnitType::GetUnitAttribute(locatorName, s_sLocator, properties))
    {
        ALocator* locator = building.GetAnimatableObject()->GetLocatorSet()->GetLocator(*locatorName);
        if (locator)
        {
            m_iLocatorID = locator->GetID();
        }
    }
}
