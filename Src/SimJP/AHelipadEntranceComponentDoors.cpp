// AHelipadEntranceComponent: the doors of the hangar.
#include "AComponentClasses.h"
#include "AUnitHelicopter.h"
#include "AUnitBuilding.h"
#include "ADoorAnimation.h"

void AHelipadEntranceComponent::SetMainDoors(bool open)
{
    if (m_iMainDoorAnimation != -1)
    {
        ADoorAnimation& door = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iMainDoorAnimation));
        if (open)
        {
            door.ForceDoorOpen();
        }
        else
        {
            door.ForceDoorClosed();
        }
    }
}

void AHelipadEntranceComponent::SetMainDoorsRepeat(bool open)
{
    if (m_iMainDoorAnimation != -1)
    {
        ADoorAnimation& door = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iMainDoorAnimation));
        if (open)
        {
            door.ForceDoorOpenRepeat();
        }
        else
        {
            door.ForceDoorClosedRepeat();
        }
    }
}

void AHelipadEntranceComponent::UpdateParkState(AParkManager::ParkState state)
{
    switch (state)
    {
    case 4:
        SetMainDoors(true);
        break;
    case 2:
    case 1:
        SetMainDoors(state == 2 ? true : false);
        if (state == 2)
        {
            return;
        }
        break;
    }
    AUnitHelicopter* helicopter = GetLastHelicopter();
    if (helicopter)
    {
        helicopter->OrdersBroken();
        CancelArrival();
    }
    m_oHelicopter = 0;
}
