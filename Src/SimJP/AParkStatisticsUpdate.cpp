// AParkStatistics: names the figures of the park and moves them on with every game week.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkStatistics.h"
#include "AAccessorTable.h"
#include "AMissionController.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

// The ends of the accessor names: one figure for every period
static const char* const s_aszPeriodNames[11] = {
    "NewWeek", "NewMonth", "NewQuarter", "NewHalfYear", "NewYear",
    "LastWeek", "LastMonth", "LastQuarter", "LastHalfYear", "LastYear",
    "Total"
};

AParkStatistics::AParkStatistics()
    : m_iWeeksCount(0), m_iMonthsCount(0), m_iQuartersCount(0), m_fNextWeek(AParkManager::GAMEWEEKS_TO_ACTUALSECONDS), m_bNewQuarter(false), m_oEventEmitter(this)
{
    m_aStatistics[0].Initialise("VisitorArrivals", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[1].Initialise("VisitorPopulation", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[2].Initialise("VisitorSatisfaction", Statistic::MODE_AVERAGE, 24, 24, 24);
    m_aStatistics[3].Initialise("VisitorFatalitiesCount", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[4].Initialise("VisitorFatalitiesExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[5].Initialise("VisitorRescues", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[6].Initialise("VisitorAverageSec", Statistic::MODE_AVERAGE, 24, 24, 24);
    m_aStatistics[7].Initialise("VisitorAverageSat", Statistic::MODE_AVERAGE, 24, 24, 24);
    m_aStatistics[8].Initialise("VisitorAverageDExp", Statistic::MODE_AVERAGE, 24, 24, 24);
    m_aStatistics[9].Initialise("DinosaurBreakouts", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[10].Initialise("DinosaurSpecies", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[11].Initialise("DinosaurPopulation", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[12].Initialise("DinosaurPopSmallHerbivores", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[13].Initialise("DinosaurPopLargeHerbivores", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[14].Initialise("DinosaurPopSmallCarnivores", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[15].Initialise("DinosaurPopLargeCarnivores", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[16].Initialise("StructureCount", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[17].Initialise("StructureIncome", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[18].Initialise("StructureExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[19].Initialise("InfrastructureExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[20].Initialise("DinosaurExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[22].Initialise("DinosaurAndFatalityExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[21].Initialise("DinosaurIncome", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[23].Initialise("ResearchExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[24].Initialise("StaffFatalitiesCount", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[25].Initialise("ParkGateIncome", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[26].Initialise("PlayerCash", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[27].Initialise("StructureProfit", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[28].Initialise("ParkRating", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[29].Initialise("CPHIL", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[30].Initialise("TaxRate", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[31].Initialise("TaxPaid", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[32].Initialise("TotalProfit", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[33].Initialise("TotalIncome", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[34].Initialise("TotalExpense", Statistic::MODE_SUM, 24, 24, 24);
    m_aStatistics[35].Initialise("StaffPopulation", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[36].Initialise("CleanerPopulation", Statistic::MODE_CURRENT, 24, 24, 24);
    m_aStatistics[37].Initialise("RangerHelicopterPopulation", Statistic::MODE_CURRENT, 24, 24, 24);
    for (int type = 0; type < NUM_STATISTICS; type++)
    {
        Toshi::TCString name;
        for (int period = 0; period < 11; period++)
        {
            int indices[2];
            indices[0] = type;
            indices[1] = period;
            name.Format("%s%s", m_aStatistics[type].GetName()->GetString(0), s_aszPeriodNames[period]);
            m_oAccessorTable.AddAccessor(new AIndexedAccessor(name, indices, 2, static_cast<AIndexedAccessor::GetFunction>(&AParkStatistics::AccessGet), 0, 0, 0));
        }
    }
}

AParkStatistics::~AParkStatistics()
{
}

void AParkStatistics::TimeUpdate(float time)
{
    m_bNewQuarter = false;
    if (time >= m_fNextWeek)
    {
        m_fNextWeek = time + AParkManager::GAMEWEEKS_TO_ACTUALSECONDS;
        m_iWeeksCount++;
        if (m_iWeeksCount == 4)
        {
            m_iWeeksCount = 0;
            m_iMonthsCount++;
            if (m_iMonthsCount == 3)
            {
                m_bNewQuarter = true;
                m_iMonthsCount = 0;
                m_iQuartersCount++;
                for (int i = 0; i < NUM_STATISTICS; i++)
                {
                    m_aStatistics[i].f5d50e0();
                }
            }
            for (int i = 0; i < NUM_STATISTICS; i++)
            {
                m_aStatistics[i].f5d5080();
            }
        }
        for (int i = 0; i < NUM_STATISTICS; i++)
        {
            m_aStatistics[i].f5d5030();
        }
    }
    if (m_bNewQuarter)
    {
        AMissionController* missions = g_oTheApp.GetRootTask()->GetMissionController();
        if (missions->IsFreePlay() == true && !missions->IsMissionSiteB(-1))
        {
            AParkManager::GetParkInfo()->UpdateFinancialQuarter();
            ParkStatisticsEvent event;
            event.m_iType = 0;
            m_oEventEmitter.Throw(event);
        }
    }
}

AParkStatistics::StatisticType AParkStatistics::FindStatisticType(const Toshi::TPCString& name) const
{
    int type;
    for (type = 0; type < NUM_STATISTICS; type++)
    {
        if (m_aStatistics[type].GetName() == name)
        {
            return static_cast<StatisticType>(type);
        }
    }
    return static_cast<StatisticType>(type);
}

void AParkStatistics::AccessGet(int* const indices, int numIndices, PPropertyValue& value)
{
    value = m_aStatistics[indices[0]].f5d5210(indices[1]);
}
