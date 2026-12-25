// AParkInfo: breakouts and deaths, in all and recently.
#include "AParkInfo.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "PPropertyValue.h"

void AParkInfo::GetBreakoutsTotal(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(9)).f5d56d0());
}

void AParkInfo::GetBreakoutsRecent(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(9)).f5d51b0(0));
}

void AParkInfo::GetVisFatalityTotal(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(3)).f5d56d0());
}

void AParkInfo::GetVisFatalityRecent(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(3)).f5d51b0(0));
}

void AParkInfo::GetStaffFatalityTotal(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(24)).f5d56d0());
}

void AParkInfo::GetStaffFatalityRecent(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(24)).f5d51b0(0));
}
