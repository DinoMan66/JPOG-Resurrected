// AParkStatistics: the figures the park keeps about itself.
#include "AParkStatistics.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkStatistics)

Toshi::TEmitter<AParkStatistics, AParkStatistics::ParkStatisticsEvent>& AParkStatistics::GetEventEmitter()
{
    return m_oEventEmitter;
}

int AParkStatistics::GetCurrentQuartersCount()
{
    return m_iQuartersCount;
}

int AParkStatistics::GetCurrentMonthsCount()
{
    return m_iMonthsCount;
}

int AParkStatistics::GetCurrentWeeksCount()
{
    return m_iWeeksCount;
}

AAccessorTable* AParkStatistics::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(m_aAccessorTable);
}

bool AParkStatistics::IsNewQuarter()
{
    return m_bNewQuarter;
}

const AParkStatistics::Statistic& AParkStatistics::GetStatistic(StatisticType type) const
{
    return m_aStatistics[type];
}
