// ACommonBuildingComponent: saving.
#include "ACommonBuildingComponent.h"
#include "ASaveData.h"

bool ACommonBuildingComponent::Serialise(ASaveData& data)
{
    data.PutValue("LastMonthProfit", m_iLastMonthProfit);
    data.PutValue("NewMonthProfit", m_iNewMonthProfit);
    data.PutValue("TotalProfit", m_iTotalProfit);
    data.PutValue("LastMonthThroughput", m_iLastMonthThroughput);
    data.PutValue("NewMonthThroughput", m_iNewMonthThroughput);
    data.PutValue("TotalThroughput", m_iTotalThroughput);
    data.PutValue("Cleanliness", m_fCleanliness);
    data.PutValue("AvIncSat", m_fAvIncSat);
    data.PutValue("Population", m_iPopulation);
    data.PutValue("Health", m_iHealth);
    data.PutValue("CleanPriority", m_fCleanPriority);
    data.PutValue("Flags", m_uiFlags);
    data.PutValue("DinoInsideCount", m_ucDinosaursInside);
    data.PutValue("CowerTime", m_fCowerTime);
    data.PutValue("QuarterProfit", m_iQuarterProfit);
    data.PutValue("QuarterThroughput", m_iQuarterThroughput);
    return true;
}
