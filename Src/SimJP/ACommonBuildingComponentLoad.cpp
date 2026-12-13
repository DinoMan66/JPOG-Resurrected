// ACommonBuildingComponent: loading.
#include "ACommonBuildingComponent.h"
#include "ASaveData.h"

bool ACommonBuildingComponent::Deserialise(ASaveData& data)
{
    data.GetValue("LastMonthProfit", m_iLastMonthProfit);
    data.GetValue("NewMonthProfit", m_iNewMonthProfit);
    data.GetValue("TotalProfit", m_iTotalProfit);
    data.GetValue("LastMonthThroughput", m_iLastMonthThroughput);
    data.GetValue("NewMonthThroughput", m_iNewMonthThroughput);
    data.GetValue("TotalThroughput", m_iTotalThroughput);
    data.GetValue("Cleanliness", m_fCleanliness);
    data.GetValue("AvIncSat", m_fAvIncSat);
    data.GetValue("Population", m_iPopulation);
    data.GetValue("Health", m_iHealth);
    data.GetValue("CleanPriority", m_fCleanPriority);
    data.GetValue("Flags", m_uiFlags);
    data.GetValue("DinoInsideCount", m_ucDinosaursInside);
    data.GetValue("CowerTime", m_fCowerTime);
    // Saves before version 2 have no quarter figures.
    if (data.GetClassVersionMajor(m_sClass) < 2) {
        m_iQuarterProfit = m_iNewMonthProfit + m_iLastMonthProfit;
        m_iQuarterThroughput = m_iNewMonthThroughput + m_iLastMonthThroughput;
    } else {
        data.GetValue("QuarterProfit", m_iQuarterProfit);
        data.GetValue("QuarterThroughput", m_iQuarterThroughput);
    }
    return true;
}
