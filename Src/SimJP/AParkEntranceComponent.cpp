// AParkEntranceComponent: the part of the park entrance that receives visitors.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "TMath.h"
#include "AParkTime.h"
#include "AParkEntranceComponent.h"
#include "AUnitBuilding.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FACTORY(AParkEntranceComponent)

int AParkEntranceComponent::GetBaseExpectedFee() const
{
    return 0;
}

AVisitorInterface::VisitorDrive AParkEntranceComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(5);
}

void AParkEntranceComponent::UpdateParkState(AParkManager::ParkState state)
{
}

void AParkEntranceComponent::HaveDeparted()
{
    m_iArrival = -1;
}

bool AParkEntranceComponent::IsArrivalInProgress() const
{
    return m_iArrival != -1;
}

void AParkEntranceComponent::SetUpgradeATM(const PPropertyValue& value)
{
    m_bUpgradeATM = value.GetBoolean();
}

void AParkEntranceComponent::SetUpgradeUmbrellas(const PPropertyValue& value)
{
    m_bUpgradeUmbrellas = value.GetBoolean();
}

AAccessorTable* __stdcall AParkEntranceComponent::StaticGetAccessorTable()
{
    return &sm_oAccessorTable;
}

AAccessorTable* AParkEntranceComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

void AParkEntranceComponent::SetTimerToArrival(float time)
{
    m_fArrivalTime = g_850054->GetTotalParkTime() + time;
}

void AParkEntranceComponent::CancelArrival()
{
    m_fArrivalTime = Toshi::TMath::MAXFLOAT;
    m_iArrival = -1;
}

void AParkEntranceComponent::SetVisitorInPark(AVisitorInterface* visitor)
{
    reinterpret_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->UnitEnterBuildingNetwork(
        *visitor, static_cast<AInteriorNetworkNames::NetworkTypes>(2), 0);
}

// The named properties that the dialogs read and change.
void __stdcall AParkEntranceComponent::InitialiseStatic()
{
    sm_oAccessorTable.AddAccessor(new AUpgradeAccessor("ParkEntranceUmbrellas",
        static_cast<AAccessor::SetFunction>(&AParkEntranceComponent::SetUpgradeUmbrellas)));
    sm_oAccessorTable.AddAccessor(new AUpgradeAccessor("ParkEntranceATM",
        static_cast<AAccessor::SetFunction>(&AParkEntranceComponent::SetUpgradeATM)));
    sm_oAccessorTable.AddAccessor("ParkNextArrival",
        static_cast<AAccessor::GetFunction>(&AParkEntranceComponent::GetParkNextArrival));
}
