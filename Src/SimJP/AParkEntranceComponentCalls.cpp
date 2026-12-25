// AParkEntranceComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "TMath.h"
#include "AParkTime.h"
#include "AParkEntranceComponent.h"
#include "AUnitBuilding.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

void AParkEntranceComponent::HaveArrival()
{
    SetTimerToArrival(m_fArrivalDelay);
}
