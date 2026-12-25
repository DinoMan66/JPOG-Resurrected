// AParkStatistics: setting and adding to a figure. Nothing is counted while a park is being loaded.
#include "AParkStatistics.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AParkStatistics::SetStatistic(StatisticType type, float value)
{
    if (!g_oTheApp.GetRootTask()->IsDeserialising())
    {
        m_aStatistics[type].f5d4f60(value);
    }
}

void AParkStatistics::AccumulateStatistic(StatisticType type, float amount)
{
    if (!g_oTheApp.GetRootTask()->IsDeserialising())
    {
        m_aStatistics[type].f5d4fa0(amount);
    }
}
