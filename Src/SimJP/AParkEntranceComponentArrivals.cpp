// AParkEntranceComponent: the arrival of visitors.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkEntranceComponent.h"
#include "ACommonBuildingComponent.h"
#include "ARoadPoint.h"
#include "ARoadSegment.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "APlayerInfo.h"
#include "ASaveData.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AVisitorInterface.h"
#include "TMath.h"
#include "TSystem.h"

AParkEntranceComponent::AParkEntranceComponent()
    : m_fArrivalDelay(1.0f), m_fRepeatedDelay(1.0f), m_fArrivalTime(Toshi::TMath::MAXFLOAT), m_bUpgradeUmbrellas(false), m_iArrival(0), m_uiEntryFee(0)
{
}

AParkEntranceComponent::~AParkEntranceComponent()
{
    AParkManager::GetParkInfo()->RemoveParkEntrance(this);
}

void AParkEntranceComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisComponent::Initialise(unit, properties);
    m_iArrival = -1;
    m_uiEntryFee = 0;
    AUnitFactoryUnitType::GetUnitAttribute(m_fArrivalDelay, "SpawnInitialDelay", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fRepeatedDelay, "SpawnRepeatedDelay", properties);
    AParkManager::GetParkInfo()->AddParkEntrance(this);
}

bool AParkEntranceComponent::Serialise(ASaveData& data)
{
    AVisComponent::Serialise(data);
    data.PutValue("ArrivalTime", m_fArrivalTime);
    data.PutValue("CurrentNumVis", m_iArrival);
    data.PutValue("CurrentEFEE", m_uiEntryFee);
    return true;
}

bool AParkEntranceComponent::Deserialise(ASaveData& data)
{
    AVisComponent::Deserialise(data);
    data.GetValue("ArrivalTime", m_fArrivalTime);
    data.GetValue("CurrentNumVis", m_iArrival);
    data.GetValue("CurrentEFEE", m_uiEntryFee);
    return true;
}

bool AParkEntranceComponent::IsArrivalBlocked() const
{
    AUnitBuilding* building = static_cast<AUnitBuilding*>(m_pOwner->m_pUnit);
    if (!building->IsBuildingFull() && building->IsConnectedToRoad() == true)
    {
        ARoadPoint* roadPoint = building->GetFirstRoadPoint();
        if (roadPoint)
        {
            ARoadSegment* segment = roadPoint->GetRandomNonFullSegment(0, false);
            if (segment && !segment->IsFull())
            {
                return false;
            }
        }
    }
    return true;
}

void AParkEntranceComponent::ArrivalEvent()
{
    if (m_uiEntryFee > 0)
    {
        static_cast<AUnitBuilding*>(GetOwner())->GetCommonBuildingComponent()->HaveIncome(m_uiEntryFee, static_cast<APlayerInfo::MoneyType>(1));
    }
    AVisitorInterface* visitor = AVisitorInterface::SpawnNewVisitor(m_uiEntryFee, -1);
    if (m_bUpgradeUmbrellas)
    {
        visitor->SetHasUmbrella(true);
    }
    if (m_bUpgradeATM)
    {
        visitor->ApplyATMEffect();
    }
    SetVisitorInPark(visitor);
    m_iArrival--;
    if (m_iArrival > 0)
    {
        SetTimerToArrival(m_fRepeatedDelay);
    }
    else
    {
        m_fArrivalTime = Toshi::TMath::MAXFLOAT;
        StartDeparture();
    }
}

void AParkEntranceComponent::InitiateArrival(unsigned int visitors, unsigned int entryFee)
{
    m_iArrival = visitors;
    m_uiEntryFee = entryFee;
    StartArrival();
}
