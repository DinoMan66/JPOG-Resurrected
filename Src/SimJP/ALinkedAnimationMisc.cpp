// ALinkedAnimation: starts when a user of the path enters.
#include "ALinkedAnimation.h"
#include "AUnitFactoryUnitType.h"

void ALinkedAnimation::PathUserEnter(AUnit&, int)
{
    if (!IsAnimationPlaying(m_oAnimation))
    {
        PlayAnimation(m_oAnimation, false, true);
    }
}

void ALinkedAnimation::Create(AUnitBuilding& building, int index, const PProperties* properties)
{
    ABuildingAnimation::Create(building, index, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_oAnimation, "Name", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_oEndAnimation, "EndName", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fEndWaitPeriod, "EndWaitPeriod", properties);
    int enterLock = 0;
    if (AUnitFactoryUnitType::GetUnitAttribute(enterLock, "EnterLock", properties) && enterLock > 0)
    {
        m_ucFlags |= 0;
    }
}
