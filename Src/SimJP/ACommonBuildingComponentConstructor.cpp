// ACommonBuildingComponent: construction.
#include "ACommonBuildingComponent.h"
#include "TNewDelete.h"

ACommonBuildingComponent::ACommonBuildingComponent()
    : AUnitComponent(true)
    , m_iLastMonthProfit(0)
    , m_iNewMonthProfit(0)
    , m_iQuarterProfit(0)
    , m_iTotalProfit(0)
    , m_iLastMonthThroughput(0)
    , m_iNewMonthThroughput(0)
    , m_iQuarterThroughput(0)
    , m_iTotalThroughput(0)
    , m_fCleanliness(1.0f)
    , m_fAvIncSat(0.0f)
    , m_iPopulation(0)
    , m_iHealth(0)
    , m_fCleanPriority(0.0f)
    , m_uiFlags(0)
    , m_ucDinosaursInside(0)
    , m_fCowerTime(-1.0f)
{
}
