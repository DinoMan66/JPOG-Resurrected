// AParkInfo: construction and destruction.
#include "AParkInfo.h"
#include "AHeadOfficePerformanceData.h"
#include "AParkEntranceComponent.h"
#include "TNewDelete.h"

extern float g_8c49b4;                     // the satisfaction of a new park
extern float g_8c52ac;                     // the time until the fossil market changes for the first time

AParkInfo::AParkInfo()
    : m_fESAT(g_8c49b4),
      m_fCurrentESAT(g_8c49b4),
      m_uiVisitorPopulation(0),
      m_fVisitorThroughput(0.0f),
      m_fAverageSec(0.5f),
      m_fAveragePop(0.0f),
      m_fHeliLoading(0.0f),
      m_fHeliPeriod(Toshi::TMath::MAXFLOAT),
      m_fNextArrivalTime(Toshi::TMath::MAXFLOAT),
      m_bHaveHadArrival(false),
      m_fTerrainScore(0.0f),
      m_fParkDensity(0.0f),
      m_fNextVDistUpdateTime(0.0f),
      m_fNextFossilMarketTime(g_8c52ac),
      m_oParkRatingChangeEmitter(this),
      m_oFatalityEmitter(this),
      m_bBdayEvent(false),
      m_bFatalityEvent(false),
      m_bOneTimeOneStarParkRatingEvent(false),
      m_bOneTimeThreeStarParkRatingEvent(false),
      m_bOneTimeFiveStarParkRatingEvent(false),
      m_bHasFinancialWarning(false),
      m_unk11E(0),
      m_iParkOpenedDay(-1),
      m_iParkOpenedTime(-1),
      m_pPerformanceData(0),
      m_bCheatNoFatalityCost(false),
      m_iCurrent10Rating(0),
      m_iHighest10Rating(0),
      m_fVisitorFatalityMailTime(-sm_fFatalityMailPeriod)
{
    int i;
    int j;
    m_piThoughts = new int[57];
    for (i = 0; i < 57; i++)
    {
        m_piThoughts[i] = 0;
    }
    for (i = 0; i < 3; i++)
    {
        m_aiTopThoughts[i] = 0;
    }
    for (i = 0; i < NUM_VISITOR_TYPES; i++)
    {
        m_apiThoughtsOfType[i] = new int[57];
        for (j = 0; j < 57; j++)
        {
            m_apiThoughtsOfType[i][j] = 0;
        }
        m_aiTopThoughtsOfType[i] = 0;
        m_aiVisitorPopulation[i] = 0;
        m_afVisitorSat[i] = 0.0f;
        m_afVisitorSec[i] = 0.0f;
        m_afVisitorDExp[i] = 0.0f;
    }
    for (i = 0; i < 4; i++)
    {
        m_afVDistWeights[i] = 0.0f;
        m_afVDistWeightsFinal[i] = 0.0f;
        m_afVDistOffsetAdv[i] = 0.0f;
    }
    m_pPerformanceData = new AHeadOfficePerformanceData;
}

// The entrances belong to the buildings: they only leave the list
AParkInfo::~AParkInfo()
{
    delete[] m_piThoughts;
    for (int i = 0; i < NUM_VISITOR_TYPES; i++)
    {
        delete[] m_apiThoughtsOfType[i];
    }
    m_oParkEntrances.RemoveAll();
    delete m_pPerformanceData;
}
