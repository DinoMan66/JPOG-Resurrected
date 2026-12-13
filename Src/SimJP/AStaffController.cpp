// AStaffController: hires, fires and pays one kind of park staff.
#include "AStaffController.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AStaffController)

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

int AStaffController::GetNumStaff()
{
    return m_iNumStaff;
}

int AStaffController::GetMaxStaff()
{
    return m_iMaxStaff;
}

AAccessorTable* AStaffController::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b72d0);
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
    enabled = visible = CanJumpToStaff();
}

void AStaffController::CanFireStaffButton(bool& visible, bool& enabled)
{
    enabled = visible = CanFireStaff();
}

void AStaffController::CanHireStaffButton(bool& visible, bool& enabled)
{
    enabled = visible = CanHireStaff();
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
