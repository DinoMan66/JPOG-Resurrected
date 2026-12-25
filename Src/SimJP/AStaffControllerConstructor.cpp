// AStaffController: construction.
#include "AStaffController.h"
#include "TNewDelete.h"

AStaffController::AStaffController()
    : AUnitComponent(true)
    , m_iMinStaff(0)
    , m_iMaxStaff(10)
    , m_iNumStaff(0)
    , m_fWagePerStaff(0.0f)
    , m_iLastMonthProfit(0)
    , m_iNewMonthProfit(0)
    , m_iTotalProfit(0)
    , m_bFireStaffOnDamage(false)
{
}
