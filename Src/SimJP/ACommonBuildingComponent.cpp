// ACommonBuildingComponent: money, cleanliness and visitors of a park building.
#include "ACommonBuildingComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACommonBuildingComponent)

namespace
{
inline float Lerp(float from, float to, float t)
{
    return from * (1.0f - t) + to * t;
}
}

float ACommonBuildingComponent::GetHealthRatio() const
{
    return static_cast<float>(GetHealth()) / static_cast<float>(GetMaxHealth());
}

bool ACommonBuildingComponent::IsDinosaurInside() const
{
    return m_ucDinosaursInside != 0;
}

int ACommonBuildingComponent::GetCapacity() const
{
    return GetUnitStaticData()->m_iCapacity;
}

int ACommonBuildingComponent::GetPopulation() const
{
    return m_iPopulation;
}

const ACommonBuildingData* ACommonBuildingComponent::GetCommonData() const
{
    return static_cast<const ACommonBuildingData*>(GetUnitStaticData());
}

ACommonBuildingData* ACommonBuildingComponent::GetCommonData()
{
    return static_cast<ACommonBuildingData*>(GetUnitStaticData());
}

bool ACommonBuildingComponent::IsCleanNowRequested() const
{
    return (m_uiFlags & 1) != 0;
}

float ACommonBuildingComponent::GetCleanPriority() const
{
    return m_fCleanPriority;
}

float ACommonBuildingComponent::GetCleanliness() const
{
    return m_fCleanliness;
}

void ACommonBuildingComponent::DinosaurExited()
{
    m_ucDinosaursInside--;
}

int ACommonBuildingComponent::GetLastMonthCost()
{
    return -m_iLastMonthProfit;
}

int ACommonBuildingComponent::GetQuarterThroughput()
{
    return m_iQuarterThroughput;
}

int ACommonBuildingComponent::GetQuarterProfit()
{
    return m_iQuarterProfit;
}

AAccessorTable* ACommonBuildingComponent::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(ms_oAccessorTable);
}

void ACommonBuildingComponent::AddSatChange(float change)
{
    m_fAvIncSat = Lerp(m_fAvIncSat, change, 0.5f);
}

bool ACommonBuildingComponent::IsLockedScaredVisitors()
{
    return (m_uiFlags & 2) != 0;
}

void ACommonBuildingComponent::HaveExpense(int amount, APlayerInfo::MoneyType type)
{
    f4ee550(0, amount, static_cast<APlayerInfo::MoneyType>(2), type);
}

void ACommonBuildingComponent::HaveIncome(int amount, APlayerInfo::MoneyType type)
{
    f4ee550(amount, 0, type, static_cast<APlayerInfo::MoneyType>(5));
}

const Toshi::TClass* ACommonBuildingComponent::GetStaticDataClass()
{
    return &ACommonBuildingData::m_sClass;
}

void ACommonBuildingComponent::GetHealth(PPropertyValue& value)
{
    value = m_iHealth;
}

void ACommonBuildingComponent::GetCapacity(PPropertyValue& value)
{
    value = GetCapacity();
}

void ACommonBuildingComponent::GetPopulation(PPropertyValue& value)
{
    value = m_iPopulation;
}

void ACommonBuildingComponent::GetAvIncSat(PPropertyValue& value)
{
    value = m_fAvIncSat;
}

void ACommonBuildingComponent::GetCleanNowRequest(PPropertyValue& value)
{
    value = (m_uiFlags & 1) != 0;
}

void ACommonBuildingComponent::GetCleanPriority(PPropertyValue& value)
{
    value = m_fCleanPriority;
}

void ACommonBuildingComponent::GetCleanliness(PPropertyValue& value)
{
    value = m_fCleanliness;
}

void ACommonBuildingComponent::GetTotalThroughput(PPropertyValue& value)
{
    value = m_iTotalThroughput;
}

void ACommonBuildingComponent::GetNewMonthThroughput(PPropertyValue& value)
{
    value = m_iNewMonthThroughput;
}

void ACommonBuildingComponent::GetLastMonthThroughput(PPropertyValue& value)
{
    value = m_iLastMonthThroughput;
}

void ACommonBuildingComponent::GetTotalProfit(PPropertyValue& value)
{
    value = m_iTotalProfit;
}

void ACommonBuildingComponent::GetNewMonthProfit(PPropertyValue& value)
{
    value = m_iNewMonthProfit;
}

void ACommonBuildingComponent::GetLastMonthProfit(PPropertyValue& value)
{
    value = m_iLastMonthProfit;
}
