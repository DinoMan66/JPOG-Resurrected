// AParkInfo: ratings and visitor statistics of the park.
#include "TMath.h"
#include "AParkInfo.h"
#include "AUnitBuilding.h"
#include "APlayerInfo.h"

extern APlayerInfo* g_85004c;
#include "PPropertyValue.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ARootTask.h"
#include "AVisitorInterface.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern float g_d2da3c;

extern int g_8c54d0;
extern APlayerInfo* g_85004c;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkInfo)

void AParkInfo::ClearPerformanceData()
{
    m_pPerformanceData->Clear();
}

void AParkInfo::ToggleCheatNoFatalityCost()
{
    m_bCheatNoFatalityCost = !m_bCheatNoFatalityCost;
}

AHeadOfficePerformanceData* AParkInfo::GetHeadOfficePerformanceData()
{
    return m_pPerformanceData;
}

float AParkInfo::GetParkDensity()
{
    return m_fParkDensity;
}

AAccessorTable* AParkInfo::GetAccessorTable()
{
    return &m_oAccessorTable;
}

bool AParkInfo::DoesParkEntranceExist()
{
    return GetNumParkEntrances() > 0;
}

void AParkInfo::SetNextArrivalTime(float time)
{
    m_fNextArrivalTime = time;
}

float AParkInfo::GetNextArrivalTime() const
{
    return m_fNextArrivalTime;
}

float AParkInfo::GetAveragePop() const
{
    return m_fAveragePop;
}

float AParkInfo::GetAverageSec() const
{
    return m_fAverageSec;
}

int AParkInfo::GetVisitorPopulation()
{
    return m_uiVisitorPopulation;
}

int AParkInfo::GetHighest10Rating() const
{
    return m_iHighest10Rating;
}

float AParkInfo::GetCurrentESAT() const
{
    return m_fCurrentESAT;
}

AUnitBuilding* AParkInfo::GetJPIBuilding()
{
    return static_cast<AUnitBuilding*>(m_pJPIBuilding == 0 ? 0 : m_pJPIBuilding->GetUnit());
}

void AParkInfo::UpdateDensity()
{
    m_fParkDensity = CalculateDensity();
    UpdateThroughput();
}

void AParkInfo::SetVisitorFatalityMailTime(float time)
{
    m_fVisitorFatalityMailTime = time;
}

void AParkInfo::SetAverageSec(float security)
{
    m_fAverageSec = security;
}

void AParkInfo::HaveHadHerbivoreSlaughter()
{
    m_pPerformanceData->HaveHadHerbSlaughter();
}

void AParkInfo::HaveHadTornadoFatality()
{
    m_pPerformanceData->HaveHadTornado(1);
}

void AParkInfo::HaveHadTornado()
{
    m_pPerformanceData->HaveHadTornado(0);
}

bool __stdcall AParkInfo::OnMovieFinished(AParkInfo* parkInfo, AGameController* controller, AGameController::MovieFinishedEvent* event)
{
    return true;
}

void AParkInfo::SetParkOpened(const int& day, const int& time)
{
    m_iParkOpenedDay = day;
    m_iParkOpenedTime = time;
}

void AParkInfo::ForceSetEsat(float esat)
{
    ChangeESAT(esat, true);
}

int AParkInfo::GetNumWaitingTasksRanger()
{
    return AParkManager::GetParkManager()->GetRangerControllerList()->NumUnclaimedTargets();
}

int AParkInfo::GetNumWaitingTasksCleaner()
{
    return AParkManager::GetParkManager()->GetCleanerControllerList()->NumUnclaimedTargets();
}

float AParkInfo::GetVisitorEnvironmentalDExp()
{
    return m_fVisitorEnvironmentalDExp;
}

float AParkInfo::GetVisitorNonViolentDExp()
{
    return m_fVisitorNonViolentDExp;
}

float AParkInfo::GetVisitorViolentDExp()
{
    return m_fVisitorViolentDExp;
}

float AParkInfo::GetVisitorNeutralDExp()
{
    return m_fVisitorNeutralDExp;
}

float AParkInfo::GetVisitorEnvironmentalSec()
{
    return m_fVisitorEnvironmentalSec;
}

float AParkInfo::GetVisitorNonViolentSec()
{
    return m_fVisitorNonViolentSec;
}

float AParkInfo::GetVisitorViolentSec()
{
    return m_fVisitorViolentSec;
}

float AParkInfo::GetVisitorNeutralSec()
{
    return m_fVisitorNeutralSec;
}

float AParkInfo::GetVisitorEnvironmentalSat()
{
    return m_fVisitorEnvironmentalSat;
}

float AParkInfo::GetVisitorNonViolentSat()
{
    return m_fVisitorNonViolentSat;
}

float AParkInfo::GetVisitorViolentSat()
{
    return m_fVisitorViolentSat;
}

float AParkInfo::GetVisitorNeutralSat()
{
    return m_fVisitorNeutralSat;
}

int AParkInfo::GetVisitorEnvironmentalPopulation()
{
    return m_aiVisitorPopulation[VISITORTYPE_ENVIRONMENTAL];
}

int AParkInfo::GetVisitorNonViolentPopulation()
{
    return m_aiVisitorPopulation[VISITORTYPE_NONVIOLENT];
}

int AParkInfo::GetVisitorViolentPopulation()
{
    return m_aiVisitorPopulation[VISITORTYPE_VIOLENT];
}

int AParkInfo::GetVisitorNeutralPopulation()
{
    return m_aiVisitorPopulation[VISITORTYPE_NEUTRAL];
}

void AParkInfo::GetParkSecurityRating(PPropertyValue& value)
{
    value = m_fAverageSec;
}

void AParkInfo::GetParkDensity(PPropertyValue& value)
{
    value = m_fParkDensity;
}

void AParkInfo::GetParkPopulation(PPropertyValue& value)
{
    value = static_cast<int>(m_uiVisitorPopulation);
}

void AParkInfo::GetParkStatus(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetParkManager()->GetParkState());
}

int AParkInfo::GetNumParkEntrances()
{
    return m_oParkEntrances.Count();
}

Toshi::TEmitter<AParkInfo, AParkInfo::ParkRatingChangeEvent>& AParkInfo::GetParkRatingChangeEmitter()
{
    return m_oParkRatingChangeEmitter;
}

Toshi::TEmitter<AParkInfo, AParkInfo::HumanFatalityEvent>& AParkInfo::GetFatalityEmitter()
{
    return m_oFatalityEmitter;
}

int AParkInfo::GetCurrentMaxPopulation()
{
    return g_8c54d0;
}

float AParkInfo::CalculateParkVDistStaticAnalysisOffset(int)
{
    return g_d2da3c;
}

void AParkInfo::GetParkCapacity(PPropertyValue& value)
{
    value = g_8c54d0;
}

void AParkInfo::GetParkEntryFee(PPropertyValue& value)
{
    value = static_cast<int>(g_85004c->m_uiEntryFee);
}

// The entry fee moves up or down by a step that grows with the fee.
void AParkInfo::ModifyParkEntryFee(const PPropertyValue& value)
{
    int fee = g_85004c->m_uiEntryFee;
    int step;
    if (value.GetInteger() >= 0)
    {
        if (fee < 400)
        {
            step = 10;
        }
        else if (fee < 1000)
        {
            step = 20;
        }
        else
        {
            step = 50;
        }
    }
    else
    {
        if (fee <= 400)
        {
            step = -10;
        }
        else if (fee <= 1000)
        {
            step = -20;
        }
        else
        {
            step = -50;
        }
    }
    g_85004c->ModifyEntryFee(step);
}

AParkInfo::ParkRatingChangeEvent& AParkInfo::ParkRatingChangeEvent::operator=(const ParkRatingChangeEvent& other)
{
    m_iNew10Rating = other.m_iNew10Rating;
    m_iOld10Rating = other.m_iOld10Rating;
    return *this;
}

int AParkInfo::ParkRatingChangeEvent::GetNew10Rating()
{
    return m_iNew10Rating;
}

void AParkInfo::ChangeSecurity(float security)
{
    m_fAverageSec = security;
    Toshi::TMath::Clip(m_fAverageSec, 0.0f, 1.0f);
}

void AParkInfo::CanModifyParkEntryFee(bool& visible, bool& enabled)
{
    int fee = g_85004c->m_uiEntryFee;
    visible = fee > 0;
    enabled = fee < static_cast<int>(g_8c54c4);
}

bool AParkInfo::IsVisitorThoughtValidFromIndex(int index)
{
    return AVisitorInterface::GetCommentDataForIndex(index).m_iFirstComment != 0x30c4;
}

AUnit* AParkInfo::HumanFatalityEvent::GetUnit()
{
    return m_oUnit.Get() == 0 ? 0 : m_oUnit.Get()->GetUnit();
}

int AParkInfo::ParkRatingChangeEvent::GetOld10Rating()
{
    return m_iOld10Rating;
}

AParkInfo::ParkRatingChangeEvent::ParkRatingChangeEvent(int new10Rating, int old10Rating)
{
    m_iNew10Rating = new10Rating;
    m_iOld10Rating = old10Rating;
}

void AParkInfo::CanModifyParkStatus(bool& visible, bool& enabled)
{
    int state = AParkManager::GetParkManager()->GetParkState();
    bool canModify = state == 2 || state == 4;
    visible = canModify;
    enabled = !canModify;
}

bool AParkInfo::CanHaveVisitorFatalityMailTime(float time)
{
    return m_fVisitorFatalityMailTime + sm_fFatalityMailPeriod <= time;
}

void AParkInfo::UpdateMonthStats()
{
    // The movie of the park's birthday, once
    if (m_iParkOpenedDay != -1 && !m_bBdayEvent)
    {
        AParkTime* parkTime = AParkManager::GetParkTime();
        if (static_cast<int>(parkTime->GetCalanderYear() + 1) >= m_iParkOpenedDay && parkTime->GetCalanderMonth() == m_iParkOpenedTime)
        {
            m_bBdayEvent = true;
            g_oTheApp.GetRootTask()->GetGameController()->QueueMovie(static_cast<AGameController::MOVIE>(2), 5.0f, false, -1.0f);
        }
    }
}

void AParkInfo::GetVisitorThoughtFromIndex(int index, int variant, PPropertyValue& value)
{
    const AVisitorCommentData& comments = AVisitorInterface::GetCommentDataForIndex(index);
    variant %= comments.m_iNumComments;
    value = Toshi::TSystem::GetLocale()->Get(comments.m_iFirstComment + variant);
}
