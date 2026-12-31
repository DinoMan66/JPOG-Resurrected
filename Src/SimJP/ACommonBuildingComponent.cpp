// ACommonBuildingComponent: money, cleanliness and visitors of a park building.
#include "AAccessorTable.h"
#include "AUnitDinosaur.h"
#include "ACommonBuildingComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "ACommonBuildingData.h"
#include "AParkManager.h"
#include "AActualStaffControllerList.h"
#include "AUnitBuilding.h"
#include "ASeparateAnimation.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "APlayerInfo.h"
#include "AParkTime.h"
#include "ASteer.h"
#include "AUnitStaff.h"
#include "AVisitorInterface.h"

extern float g_8c4c4c;
extern AParkManager* g_850030;

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(ACommonBuildingComponent)

void __stdcall ACommonBuildingComponent::InitialiseStatic()
{
    ms_oAccessorTable.Initialise(0);
    ms_oAccessorTable.AddAccessor("LastMonthProfit",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetLastMonthProfit));
    ms_oAccessorTable.AddAccessor("NewMonthProfit",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetNewMonthProfit));
    ms_oAccessorTable.AddAccessor("TotalProfit",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetTotalProfit));
    ms_oAccessorTable.AddAccessor("LastMonthThroughput",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetLastMonthThroughput));
    ms_oAccessorTable.AddAccessor("NewMonthThroughput",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetNewMonthThroughput));
    ms_oAccessorTable.AddAccessor("TotalThroughput",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetTotalThroughput));
    ms_oAccessorTable.AddAccessor("Cleanliness",
        static_cast<AAccessor::GetFunction>(static_cast<void (ACommonBuildingComponent::*)(PPropertyValue&)>(&ACommonBuildingComponent::GetCleanliness)));
    ms_oAccessorTable.AddAccessor("AvIncSat",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetAvIncSat));
    ms_oAccessorTable.AddAccessor("Population",
        static_cast<AAccessor::GetFunction>(static_cast<void (ACommonBuildingComponent::*)(PPropertyValue&)>(&ACommonBuildingComponent::GetPopulation)));
    ms_oAccessorTable.AddAccessor("Capacity",
        static_cast<AAccessor::GetFunction>(static_cast<void (ACommonBuildingComponent::*)(PPropertyValue&)>(&ACommonBuildingComponent::GetCapacity)));
    ms_oAccessorTable.AddAccessor("Health",
        static_cast<AAccessor::GetFunction>(static_cast<void (ACommonBuildingComponent::*)(PPropertyValue&)>(&ACommonBuildingComponent::GetHealth)));
    ms_oAccessorTable.AddAccessor("CleanPriority",
        static_cast<AAccessor::GetFunction>(static_cast<void (ACommonBuildingComponent::*)(PPropertyValue&)>(&ACommonBuildingComponent::GetCleanPriority)));
    ms_oAccessorTable.AddAccessor("CleanNowRequest",
        static_cast<AAccessor::GetFunction>(&ACommonBuildingComponent::GetCleanNowRequest));
    ms_oAccessorTable.AddAccessor(new AIntAccessor("QuarterProfit",
        static_cast<AIntAccessor::GetFunction>(&ACommonBuildingComponent::GetQuarterProfit)));
    ms_oAccessorTable.AddAccessor(new AIntAccessor("QuarterThroughput",
        static_cast<AIntAccessor::GetFunction>(&ACommonBuildingComponent::GetQuarterThroughput)));
    ms_oAccessorTable.AddAccessor(new AIntAccessor("LastMonthCost",
        static_cast<AIntAccessor::GetFunction>(&ACommonBuildingComponent::GetLastMonthCost)));
}

namespace
{
inline float Lerp(float from, float to, float t)
{
    return to * t + from * (1.0f - t);
}
}

float ACommonBuildingComponent::GetHealthRatio() const
{
    return static_cast<float>(GetHealth()) / static_cast<float>(GetMaxHealth());
}

int ACommonBuildingComponent::GetCapacity() const
{
    return static_cast<const ACommonBuildingData*>(GetUnitStaticData())->m_iCapacity;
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
    return &ms_oAccessorTable;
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
    HaveIncomeAndExpense(0, amount, static_cast<APlayerInfo::MoneyType>(2), type);
}

void ACommonBuildingComponent::HaveIncome(int amount, APlayerInfo::MoneyType type)
{
    HaveIncomeAndExpense(amount, 0, type, static_cast<APlayerInfo::MoneyType>(5));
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

ACommonBuildingComponent::~ACommonBuildingComponent()
{
    g_850030->GetCleanerControllerList()->RemoveServiceTarget(m_pOwner->m_pUnit);
}

void ACommonBuildingComponent::SetCleanNowRequest(bool request)
{
    if (request)
    {
        m_uiFlags |= 1;
    }
    else
    {
        m_uiFlags &= ~1;
    }
    g_850030->GetCleanerControllerList()->UpdateServiceTarget(m_pOwner->m_pUnit, static_cast<AServiceTarget::TargetType>(1));
}

bool ACommonBuildingComponent::CanHaveScaredVisitors()
{
    if (m_ucDinosaursInside)
    {
        return false;
    }
    if (m_iPopulation >= GetCommonData()->GetCowerCapacity())
    {
        return false;
    }
    return GetPopulation() == 0 || (m_uiFlags & 2) != 0;
}

bool ACommonBuildingComponent::CanHaveNormalVisitors()
{
    if (m_ucDinosaursInside)
    {
        return false;
    }
    return GetPopulation() == 0 || (m_uiFlags & 2) == 0;
}

void ACommonBuildingComponent::LockScaredVisitors()
{
    if ((m_uiFlags & 2) == 0)
    {
        if (!m_ucDinosaursInside)
        {
            StaffAnimSetAutoBlend(false);
            StaffAnimPlayCower(true);
        }
        m_uiFlags |= 2;
    }
}

void ACommonBuildingComponent::SetHealth(int health)
{
    m_iHealth = health;
    int maxHealth = GetMaxHealth();
    if (m_iHealth < 0)
    {
        m_iHealth = 0;
    }
    else if (m_iHealth > maxHealth)
    {
        m_iHealth = maxHealth;
    }
}

void ACommonBuildingComponent::ChangeHealth(int change)
{
    m_iHealth += change;
    int maxHealth = GetMaxHealth();
    if (m_iHealth < 0)
    {
        m_iHealth = 0;
    }
    else if (m_iHealth > maxHealth)
    {
        m_iHealth = maxHealth;
    }
}

ASeparateAnimation* ACommonBuildingComponent::GetStaffAnim()
{
    const ACommonBuildingData* data = GetCommonData();
    if (data->GetStaffAnimNum() >= 0)
    {
        return static_cast<ASeparateAnimation*>(&static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(data->GetStaffAnimNum()));
    }
    return 0;
}

void ACommonBuildingComponent::StaffAnimPlayNormal(bool loop)
{
    ASeparateAnimation* anim = GetStaffAnim();
    if (anim)
    {
        const ACommonBuildingData* data = GetCommonData();
        if (data->GetStaffAnimPlayNormal() >= 0)
        {
            anim->PlaySeparateAnimation(data->GetStaffAnimPlayNormal(), loop);
        }
    }
}

void ACommonBuildingComponent::StaffAnimPlayCower(bool loop)
{
    ASeparateAnimation* anim = GetStaffAnim();
    if (anim)
    {
        const ACommonBuildingData* data = GetCommonData();
        if (data->GetStaffAnimPlayCower() >= 0)
        {
            anim->PlaySeparateAnimation(data->GetStaffAnimPlayCower(), loop);
        }
    }
}

void ACommonBuildingComponent::StaffAnimStopNormal()
{
    ASeparateAnimation* anim = GetStaffAnim();
    if (anim)
    {
        const ACommonBuildingData* data = GetCommonData();
        if (data->GetStaffAnimPlayNormal() >= 0)
        {
            anim->StopSeparateAnimation(data->GetStaffAnimPlayNormal());
        }
    }
}

void ACommonBuildingComponent::StaffAnimStopCower()
{
    ASeparateAnimation* anim = GetStaffAnim();
    if (anim)
    {
        const ACommonBuildingData* data = GetCommonData();
        if (data->GetStaffAnimPlayCower() >= 0)
        {
            anim->StopSeparateAnimation(data->GetStaffAnimPlayCower());
        }
    }
}

void ACommonBuildingComponent::StaffAnimSetAutoBlend(bool blend)
{
    ASeparateAnimation* anim = GetStaffAnim();
    if (anim)
    {
        anim->GetAnimatableObject()->SetAutoBlend(blend);
    }
}

void ACommonBuildingComponent::SetCleanPriority(float priority)
{
    m_fCleanPriority = priority;
    g_850030->GetCleanerControllerList()->UpdateServiceTarget(m_pOwner->m_pUnit, static_cast<AServiceTarget::TargetType>(1));
}

void ACommonBuildingComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    m_iHealth = static_cast<ACommonBuildingData*>(GetUnitStaticData())->m_iMaxHealth;
}

// Staff leaving by path 0 play their cleaning animation first.
float ACommonBuildingComponent::GetPathExitDelay(const AUnit& unit, int path)
{
    if (path == 0)
    {
        static_cast<const AVisibleUnit&>(unit).GetAnimatableObject()->PlayAnim(sm_oStaffCleanAnim, false, false);
        return 8.0f;
    }
    return 0.0f;
}

// Visitors queued on path 1 cower until they leave it.
void ACommonBuildingComponent::UnitEnqueuedPath(AUnit& unit, int path)
{
    if (path == 1 && unit.IsVisitor())
    {
        AAnimatableObject* object = static_cast<AVisibleUnit&>(unit).GetAnimatableObject();
        object->SetAutoBlend(false);
        object->PlayAnim(sm_oStaffCowerAnim, true, false);
    }
}

void ACommonBuildingComponent::UnitDequeuedPath(AUnit& unit, int path)
{
    if (path == 1 && unit.IsVisitor())
    {
        AAnimatableObject* object = static_cast<AVisibleUnit&>(unit).GetAnimatableObject();
        object->StopAnim(sm_oStaffCowerAnim);
        object->SetAutoBlend(true);
    }
}

void ACommonBuildingComponent::HaveIncomeAndExpenseAtPosition(int income, int expense, const Toshi::TVector3& position, APlayerInfo::MoneyType incomeType, APlayerInfo::MoneyType expenseType)
{
    int profit = income - expense;
    AParkManager::GetPlayerInfo()->EarnProfit(income, incomeType);
    AParkManager::GetPlayerInfo()->HaveCost(expense, expenseType);
    m_iNewMonthProfit += profit;
    m_iTotalProfit += profit;
    m_iQuarterProfit += profit;
    AParkManager::GetPlayerInfo()->AddMoneyChange(position, profit, true);
}

int ACommonBuildingComponent::GetPathCodeForName(const Toshi::TPCString& name)
{
    int code = -1;
    if (name->CompareNoCase("Clean", -1) == 0)
    {
        code = 0;
    }
    else if (name->CompareNoCase("Hide", -1) == 0)
    {
        code = 1;
    }
    return code;
}

void ACommonBuildingComponent::DinosaurEntered()
{
    m_ucDinosaursInside++;
    if (m_ucDinosaursInside == 1)
    {
        static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->RemoveAllUnitsFromBuildingNetwork(static_cast<AUnit::LeaveBuildingReason>(3), static_cast<AInteriorNetworkNames::NetworkTypes>(1));
    }
}
