// AParkEntranceComponent: the arrivals.
#include "AParkEntranceComponent.h"
#include "AParkManager.h"
#include "AParkTime.h"

void AParkEntranceComponent::Imp_UpdateControl(float)
{
    if (AParkManager::GetParkTime()->GetTotalParkTime() >= m_fArrivalTime)
    {
        ArrivalEvent();
    }
}

bool AParkEntranceComponent::FreeForArrival() const
{
    return !IsArrivalInProgress() && !IsArrivalBlocked();
}
