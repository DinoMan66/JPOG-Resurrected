// AParkInfo: saving the state of the park.
#include "AParkInfo.h"
#include "AHeadOfficePerformanceData.h"
#include "ASaveData.h"

bool AParkInfo::Serialise(ASaveData& data)
{
    data.PutValue("BdayEvent", m_bBdayEvent);
    data.PutValue("FatalityEvent", m_bFatalityEvent);
    data.PutValue("m_bOneTimeOneStarParkRatingEvent", m_bOneTimeOneStarParkRatingEvent);
    data.PutValue("m_bOneTimeThreeStarParkRatingEvent", m_bOneTimeThreeStarParkRatingEvent);
    data.PutValue("m_bOneTimeFiveStarParkRatingEvent", m_bOneTimeFiveStarParkRatingEvent);
    data.PutValue("HasFinancialWarning", m_bHasFinancialWarning);
    data.PutValue("NextFossilMarketTime", m_fNextFossilMarketTime);
    data.PutValue("Esat", m_fESAT);
    data.PutValue("VisitorThroughput", m_fVisitorThroughput);
    data.PutValue("AverageSec", m_fAverageSec);
    data.PutValue("AveragePop", m_fAveragePop);
    data.PutValue("HeliLoading", m_fHeliLoading);
    data.PutValue("HeliPeriod", m_fHeliPeriod);
    data.PutValue("NextArrivalTime", m_fNextArrivalTime);
    data.PutValue("HaveHadArrival", m_bHaveHadArrival);
    data.PutValue("TerrainScore", m_fTerrainScore);
    data.PutValue("DensityScore", m_fParkDensity);
    data.PutValue("NextVDistUpdateTime", m_fNextVDistUpdateTime);
    data.PutValue("VDistWeights", m_afVDistWeights, 4);
    data.PutValue("VDistWeightsFinal", m_afVDistWeightsFinal, 4);
    data.PutValue("VDistOffsetAdv", m_afVDistOffsetAdv, 4);
    data.f5cbdb0(m_pPerformanceData);
    data.PutValue("Highest10Rating", m_iHighest10Rating);
    data.PutValue("DisplayedEsat", m_fCurrentESAT);
    data.PutValue("Current10Rating", m_iCurrent10Rating);
    return true;
}

bool AParkInfo::Deserialise(ASaveData& data)
{
    unsigned int version = data.GetClassVersionMinor(m_sClass);
    if (version >= 1)
    {
        data.GetValue("BdayEvent", m_bBdayEvent);
        data.GetValue("FatalityEvent", m_bFatalityEvent);
        data.GetValue("m_bOneTimeOneStarParkRatingEvent", m_bOneTimeOneStarParkRatingEvent);
        data.GetValue("m_bOneTimeThreeStarParkRatingEvent", m_bOneTimeThreeStarParkRatingEvent);
        data.GetValue("m_bOneTimeFiveStarParkRatingEvent", m_bOneTimeFiveStarParkRatingEvent);
        data.GetValue("HasFinancialWarning", m_bHasFinancialWarning);
    }
    if (version >= 2)
    {
        data.GetValue("NextFossilMarketTime", m_fNextFossilMarketTime);
    }
    data.GetValue("Esat", m_fESAT);
    data.GetValue("VisitorThroughput", m_fVisitorThroughput);
    data.GetValue("AverageSec", m_fAverageSec);
    data.GetValue("AveragePop", m_fAveragePop);
    data.GetValue("HeliLoading", m_fHeliLoading);
    data.GetValue("HeliPeriod", m_fHeliPeriod);
    data.GetValue("NextArrivalTime", m_fNextArrivalTime);
    data.GetValue("HaveHadArrival", m_bHaveHadArrival);
    data.GetValue("TerrainScore", m_fTerrainScore);
    data.GetValue("DensityScore", m_fParkDensity);
    data.GetValue("NextVDistUpdateTime", m_fNextVDistUpdateTime);
    data.GetValue("VDistWeights", m_afVDistWeights, 4);
    data.GetValue("VDistWeightsFinal", m_afVDistWeightsFinal, 4);
    data.GetValue("VDistOffsetAdv", m_afVDistOffsetAdv, 4);
    if (version < 3)
    {
        int count = 0;
        data.GetValue("NumVisThoughtCnts", count);
        data.GetValue("VisiThoughtCount", m_piThoughts, count);
        data.GetValue("NumVisThoughtCnts", count);
    }
    int* thoughts = m_piThoughts;
    for (int i = 0; i < 57; i++)
    {
        if (thoughts[i] != 0)
        {
            thoughts[i] = 0;
        }
    }
    if (data.GetClassVersionMajor(AHeadOfficePerformanceData::m_sClass) > 0)
    {
        data.f5cbd20(m_pPerformanceData);
    }
    if (version >= 4)
    {
        data.GetValue("Highest10Rating", m_iHighest10Rating);
    }
    if (version >= 5)
    {
        data.GetValue("DisplayedEsat", m_fCurrentESAT);
        data.GetValue("Current10Rating", m_iCurrent10Rating);
    }
    else
    {
        m_fCurrentESAT = m_fESAT;
        m_iCurrent10Rating = ConvertTo10Rating(m_fESAT);
    }
    m_unk11E = 1;
    ChangeESAT(m_fESAT, false);
    m_fVisitorFatalityMailTime = -sm_fFatalityMailPeriod;
    ParkRatingChangeEvent event(m_iCurrent10Rating, m_iCurrent10Rating);
    m_oParkRatingChangeEmitter.Throw(event);
    return true;
}
