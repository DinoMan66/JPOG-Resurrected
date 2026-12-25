// AHelipadEntranceComponent: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AComponentClasses.h"
#include "AParkManager.h"
#include "AUnitFactoryUnitType.h"

void AHelipadEntranceComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AParkEntranceComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMainDoorAnimation, "MainDoorAnim", properties);
    AParkManager::ParkState state = AParkManager::GetParkManager()->GetParkState();
    bool repeat = false;
    if (state != 1 && state != 0)
    {
        repeat = true;
    }
    SetMainDoorsRepeat(repeat);
}
