// AStaffController: hires, fires and pays one kind of park staff.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AStaffController.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AUnitBuilding.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AMessagePopupState.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AStaffController)

int AStaffController::GetWagesPerMonth()
{
    return static_cast<int>(static_cast<float>(m_iNumStaff) * m_fWagePerStaff);
}

void AStaffController::StaffFire(int staff)
{
    if (m_iNumStaff > m_iMinStaff)
    {
        m_iNumStaff--;
        StaffFireAux(staff, m_iNumStaff);
    }
}

void AStaffController::StaffFire()
{
    StaffFire(m_iNumStaff - 1);
}

void AStaffController::StaffHire()
{
    if (m_iNumStaff < m_iMaxStaff)
    {
        StaffHireAux(m_iNumStaff);
        m_iNumStaff++;
    }
}

int AStaffController::GetMaxStaff()
{
    return m_iMaxStaff;
}

AAccessorTable* AStaffController::GetAccessorTable()
{
    return &g_8b72d0;
}

bool AStaffController::CanFireStaff()
{
    return m_iNumStaff > m_iMinStaff;
}

bool AStaffController::CanHireStaff()
{
    return m_iNumStaff < m_iMaxStaff;
}

void AStaffController::JumpToStaff()
{
}

bool AStaffController::CanJumpToStaff()
{
    return false;
}

void AStaffController::JumpToButton(const PPropertyValue& value)
{
    JumpToStaff();
}

void AStaffController::CanJumpToButton(bool& visible, bool& enabled)
{
    visible = enabled = CanJumpToStaff();
}

void AStaffController::CanFireStaffButton(bool& visible, bool& enabled)
{
    visible = enabled = CanFireStaff();
}

void AStaffController::CanHireStaffButton(bool& visible, bool& enabled)
{
    visible = enabled = CanHireStaff();
}

void AStaffController::StaffFireAux(int staff, int remaining)
{
}

void AStaffController::StaffHireAux(int staff)
{
}

void AStaffController::GetTotalCost(PPropertyValue& value)
{
    value = -m_iTotalProfit;
}

void AStaffController::GetNewMonthCost(PPropertyValue& value)
{
    value = -m_iNewMonthProfit;
}

void AStaffController::GetLastMonthCost(PPropertyValue& value)
{
    value = -m_iLastMonthProfit;
}

void AStaffController::GetTotalProfit(PPropertyValue& value)
{
    value = m_iTotalProfit;
}

void AStaffController::GetNewMonthProfit(PPropertyValue& value)
{
    value = m_iNewMonthProfit;
}

void AStaffController::GetLastMonthProfit(PPropertyValue& value)
{
    value = m_iLastMonthProfit;
}

void AStaffController::GetMaxStaffAc(PPropertyValue& value)
{
    value = m_iMaxStaff;
}

void AStaffController::GetMinStaffAc(PPropertyValue& value)
{
    value = m_iMinStaff;
}

void AStaffController::GetNumStaffAc(PPropertyValue& value)
{
    value = m_iNumStaff;
}

void AStaffController::GetMonthlyCost(PPropertyValue& value)
{
    value = static_cast<int>(m_iNumStaff * m_fWagePerStaff);
}

int AStaffController::GetMinStaff()
{
    return m_iMinStaff;
}

// The named properties that the dialogs read and change.
void __stdcall AStaffController::InitialiseStatic()
{
    g_8b72d0.Initialise(0);
    g_8b72d0.AddAccessor("NumStaff",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetNumStaffAc));
    g_8b72d0.AddAccessor("MinStaff",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetMinStaffAc));
    g_8b72d0.AddAccessor("MaxStaff",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetMaxStaffAc));
    g_8b72d0.AddAccessor("LastMonthProfit",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetLastMonthProfit));
    g_8b72d0.AddAccessor("NewMonthProfit",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetNewMonthProfit));
    g_8b72d0.AddAccessor("TotalProfit",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetTotalProfit));
    g_8b72d0.AddAccessor("LastMonthCost",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetLastMonthCost));
    g_8b72d0.AddAccessor("NewMonthCost",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetNewMonthCost));
    g_8b72d0.AddAccessor("TotalCost",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetTotalCost));
    g_8b72d0.AddAccessor("MonthlyCost",
        static_cast<AAccessor::GetFunction>(&AStaffController::GetMonthlyCost));
    g_8b72d0.AddAccessor("HireStaff",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AStaffController::CanHireStaffButton),
        static_cast<AAccessor::SetFunction>(&AStaffController::HireStaffButton));
    g_8b72d0.AddAccessor("FireStaff",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AStaffController::CanFireStaffButton),
        static_cast<AAccessor::SetFunction>(&AStaffController::FireStaffButton));
    g_8b72d0.AddAccessor("JumpToUnit",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AStaffController::CanJumpToButton),
        static_cast<AAccessor::SetFunction>(&AStaffController::JumpToButton));
}

void AStaffController::DebugCreateAllSlaveUnits()
{
    // hire up to the maximum
    int count = m_iMaxStaff - m_iNumStaff;
    for (int i = 0; i < count; i++)
    {
        if (m_iNumStaff < m_iMaxStaff)
        {
            StaffHireAux(m_iNumStaff);
            m_iNumStaff++;
        }
    }
}

// A damaged building can't take on more staff: the player is told why instead
void AStaffController::HireStaffButton(const PPropertyValue&)
{
    if (!static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->IsDamagedStopWorking())
    {
        if (m_iNumStaff < m_iMaxStaff)
        {
            StaffHireAux(m_iNumStaff);
            m_iNumStaff++;
        }
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(5), static_cast<ASoundManager::VOICETYPE>(6));
    }
    else
    {
        AUnitBuilding::TriggerDamagedStopWorkingPopup();
    }
}
