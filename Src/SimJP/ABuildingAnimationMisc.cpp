// ABuildingAnimation: the animation runs on the owner's model.
#include "ABuildingAnimation.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AUnitBuilding.h"

ALocator* ABuildingAnimation::GetLocator()
{
    return GetOwnerBuilding().m_pAnimatableObject->GetLocatorSet()->GetLocator(GetLocatorID());
}
