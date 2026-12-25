// AUnitStaff (SimJP.exe): the constructor.
#include "AUnitStaff.h"
#include "AParkManager.h"
#include "AParkStatistics.h"

// Every staff unit counts in the park's statistics
AUnitStaff::AUnitStaff()
{
    AParkManager::GetParkStats()->AccumulateStatistic(static_cast<AParkStatistics::StatisticType>(0x23), 1.0f);
}
