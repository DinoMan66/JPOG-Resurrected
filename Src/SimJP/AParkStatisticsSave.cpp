// AParkStatistics: saving and loading.
#include "AParkStatistics.h"
#include "ASaveData.h"

bool AParkStatistics::Serialise(ASaveData& data)
{
    int statCount = 38;
    data.PutValue("StatCount", statCount);
    for (int i = 0; i < 38; i++) {
        m_aStatistics[i].Serialise(data);
    }
    data.PutValue("CurrentWeeks", m_iWeeksCount);
    data.PutValue("CurrentMonths", m_iMonthsCount);
    data.PutValue("CurrentQuarters", m_iQuartersCount);
    data.PutValue("NextWeek", m_fNextWeek);
    return true;
}

bool AParkStatistics::Deserialise(ASaveData& data)
{
    int statCount = 0;
    data.GetValue("StatCount", statCount);
    for (int i = 0; i < 38; i++) {
        m_aStatistics[i].Deserialise(data);
    }
    data.GetValue("CurrentWeeks", m_iWeeksCount);
    data.GetValue("CurrentMonths", m_iMonthsCount);
    data.GetValue("CurrentQuarters", m_iQuartersCount);
    data.GetValue("NextWeek", m_fNextWeek);
    return true;
}
