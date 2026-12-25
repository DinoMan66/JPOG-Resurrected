// AParkInfo: the park entrances, the counts of the visitors and their thoughts, and the messages.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkInfo.h"
#include "AApplication.h"
#include "ADNAManager.h"
#include "AParkEntranceComponent.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "AParkTime.h"
#include "AFeatureInfo.h"
#include "ARootTask.h"
#include "AUnitBuilding.h"
#include "ADialogClasses.h"
#include "TSystem.h"

bool AParkInfo::IsAnyArrivalOccurring() const
{
    for (Toshi::TNodeList<AParkEntranceComponent>::Iterator it = m_oParkEntrances.Begin(); it != Toshi::TNodeList<AParkEntranceComponent>::Iterator(m_oParkEntrances.End()); ++it)
    {
        if (it->IsArrivalInProgress())
        {
            return true;
        }
    }
    return false;
}

void AParkInfo::AddParkEntrance(AParkEntranceComponent* entrance)
{
    m_oParkEntrances.InsertTail(entrance);
}

void AParkInfo::RemoveParkEntrance(AParkEntranceComponent* entrance)
{
    for (Toshi::TNodeList<AParkEntranceComponent>::Iterator it = m_oParkEntrances.Begin(); it != m_oParkEntrances.End(); ++it)
    {
        if (it == entrance)
        {
            m_oParkEntrances.Remove(it.Get());
            return;
        }
    }
}

void AParkInfo::UpdateParkState(AParkManager::ParkState state)
{
    for (Toshi::TNodeList<AParkEntranceComponent>::Iterator it = m_oParkEntrances.Begin(); it != Toshi::TNodeList<AParkEntranceComponent>::Iterator(m_oParkEntrances.End()); ++it)
    {
        it->UpdateParkState(state);
    }
}

AParkEntranceComponent* AParkInfo::ChooseFreeParkEntrance()
{
    int count = 0;
    int index = 0;
    for (Toshi::TNodeList<AParkEntranceComponent>::Iterator it = m_oParkEntrances.Begin(); it != Toshi::TNodeList<AParkEntranceComponent>::Iterator(m_oParkEntrances.End()); ++it)
    {
        if (it->FreeForArrival())
        {
            count++;
        }
    }
    if (count == 0)
    {
        return 0;
    }
    int chosen = g_oApplication.GetRootTask()->GetRandom().GetInt(0, count);
    for (Toshi::TNodeList<AParkEntranceComponent>::Iterator entrance = m_oParkEntrances.Begin(); entrance != Toshi::TNodeList<AParkEntranceComponent>::Iterator(m_oParkEntrances.End()); ++entrance)
    {
        if (entrance->FreeForArrival())
        {
            index++;
            if (index > chosen)
            {
                return entrance.Get();
            }
        }
    }
    return 0;
}

void AParkInfo::AddJPIBuilding(AUnitBuilding* building)
{
    m_pJPIBuilding = building->m_oProxy;
    AFeatureInfo* features = g_oApplication.GetRootTask()->GetFeatureInfo();
    features->SetFeatureAvailable(Toshi::TSystem::GetCStringPool()->Get("ParkManager_JPInstitute"), true);
}

void AParkInfo::RemoveJPIBuilding()
{
    m_pJPIBuilding = 0;
    AFeatureInfo* features = g_oApplication.GetRootTask()->GetFeatureInfo();
    features->SetFeatureAvailable(Toshi::TSystem::GetCStringPool()->Get("ParkManager_JPInstitute"), false);
}

bool AParkInfo::CanBuildType(const Toshi::TCString& type, Toshi::TLString& reason)
{
    if (type.Compare("jpi", -1) == 0)
    {
        if (GetJPIBuilding())
        {
            reason = Toshi::TSystem::GetLocale()->Get(0x203B);
            return false;
        }
    }
    else if (type.Compare("welccntr", -1) == 0)
    {
        if (m_oParkEntrances.Count() >= 5)
        {
            reason = Toshi::TSystem::GetLocale()->Get(0x203C);
            return false;
        }
    }
    return true;
}

void AParkInfo::VisitorEnteredPark(AVisitorInterface& visitor)
{
    int type = visitor.GetVisitorTypeInfo().m_eExperienceType;
    m_uiVisitorPopulation++;
    m_aiVisitorPopulation[type]++;
    m_piThoughts[0]++;
    m_apiThoughtsOfType[type][0]++;
    AParkStatistics* statistics = AParkManager::GetParkStats();
    statistics->SetStatistic(static_cast<AParkStatistics::StatisticType>(1), static_cast<float>(m_uiVisitorPopulation));
    statistics->AccumulateStatistic(static_cast<AParkStatistics::StatisticType>(0), 1.0f);
}

void AParkInfo::VisitorChangedThought(int oldThought, int newThought, AVisitorInterface& visitor)
{
    int type = visitor.GetVisitorTypeInfo().m_eExperienceType;
    if (m_apiThoughtsOfType[type][oldThought] > 0)
    {
        m_apiThoughtsOfType[type][oldThought]--;
    }
    if (m_piThoughts[oldThought] > 0)
    {
        m_piThoughts[oldThought]--;
    }
    if (newThought >= 0)
    {
        m_piThoughts[newThought]++;
        m_apiThoughtsOfType[type][newThought]++;
    }
}

void AParkInfo::CauseMessage(MsgTypes type)
{
    Toshi::TSystem::GetLocale();
    if (type == 6 && !m_bFatalityEvent)
    {
        m_bFatalityEvent = true;
        AParkManager::GetParkEventSystem()->AddEvent(sm_cpszEvent[type], true, 3, 60.0f);
    }
    else
    {
        AParkManager::GetParkEventSystem()->AddEvent(sm_cpszEvent[type], false, 0, 0.0f);
    }
}

void AParkInfo::GetTopVisitorThought(int* const index, int unk, PPropertyValue& value)
{
    if (static_cast<unsigned int>(*index) >= m_uiVisitorPopulation)
    {
        static Toshi::TLString s_oNoThought = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(L""));
        value = s_oNoThought;
    }
    else
    {
        GetVisitorThoughtFromIndex(m_aiTopThoughts[*index], *index, value);
    }
}

void AParkInfo::GetVisitorNeutralThoughtDesc(PPropertyValue& value)
{
    if (m_aiVisitorPopulation[VISITORTYPE_NEUTRAL] == 0)
    {
        static Toshi::TLString s_oNoThought = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(L""));
        value = s_oNoThought;
    }
    else
    {
        GetVisitorThoughtFromIndex(m_aiTopThoughtsOfType[VISITORTYPE_NEUTRAL], 0, value);
    }
}

void AParkInfo::GetVisitorViolentThoughtDesc(PPropertyValue& value)
{
    if (m_aiVisitorPopulation[VISITORTYPE_NEUTRAL] == 0)
    {
        static Toshi::TLString s_oNoThought = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(L""));
        value = s_oNoThought;
    }
    else
    {
        GetVisitorThoughtFromIndex(m_aiTopThoughtsOfType[VISITORTYPE_VIOLENT], 1, value);
    }
}

void AParkInfo::GetVisitorNonViolentThoughtDesc(PPropertyValue& value)
{
    if (m_aiVisitorPopulation[VISITORTYPE_NEUTRAL] == 0)
    {
        static Toshi::TLString s_oNoThought = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(L""));
        value = s_oNoThought;
    }
    else
    {
        GetVisitorThoughtFromIndex(m_aiTopThoughtsOfType[VISITORTYPE_NONVIOLENT], 2, value);
    }
}

void AParkInfo::GetVisitorEnvironmentalThoughtDesc(PPropertyValue& value)
{
    if (m_aiVisitorPopulation[VISITORTYPE_NEUTRAL] == 0)
    {
        static Toshi::TLString s_oNoThought = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(L""));
        value = s_oNoThought;
    }
    else
    {
        GetVisitorThoughtFromIndex(m_aiTopThoughtsOfType[VISITORTYPE_ENVIRONMENTAL], 3, value);
    }
}

void AParkInfo::GetVisitorThoughtFromIndex(int index, int unk, PPropertyValue& value)
{
    const AVisitorCommentData& comments = AVisitorInterface::GetCommentDataForIndex(index);
    int comment = unk % comments.m_iNumComments;
    value = Toshi::TSystem::GetLocale()->Get(comments.m_iFirstComment + comment);
}

void AParkInfo::UpdateFinancialQuarter()
{
    m_pPerformanceData->RecalculateMessage();
    if (!m_pPerformanceData->m_bMoneyWarning)
    {
        if (m_pPerformanceData->m_bMoneyGameOver)
        {
            AHeadOfficeGameEventDialog::FadeInEvent(static_cast<AHeadOfficeGameEventDialog::EventType>(3));
        }
    }
    else
    {
        g_oApplication.GetRootTask()->GetGameController()->QueueGameEventPopup(static_cast<AGameController::GAME_EVENT_POPUP>(2), false);
    }
    if (m_pPerformanceData->m_eFaceType == 0)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x1B, false, 0, 0.0f);
    }
    else
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x1C, false, 0, 0.0f);
    }
}

void AParkInfo::UpdateMonthStats()
{
    if (m_iParkOpenedDay != -1 && !m_bBdayEvent)
    {
        AParkTime* time = AParkManager::GetParkTime();
        if (static_cast<int>(time->GetCalanderYear() + 1) >= m_iParkOpenedDay && static_cast<int>(time->GetCalanderMonth()) == m_iParkOpenedTime)
        {
            m_bBdayEvent = 1;
            g_oApplication.GetRootTask()->GetGameController()->QueueMovie(static_cast<AGameController::MOVIE>(2), 5.0f, false, -1.0f);
        }
    }
}

void AParkInfo::ForceModifyEsat(float change)
{
    float esat = m_fESAT + change;
    Toshi::TMath::Clip(esat, 0.0f, 1.0f);
    ChangeESAT(esat, true);
}
