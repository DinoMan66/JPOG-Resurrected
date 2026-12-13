// AStaffController: saving and loading.
#include "AStaffController.h"
#include "ASaveData.h"

bool AStaffController::Serialise(ASaveData& data)
{
    data.PutValue("MinStaff", m_iMinStaff);
    data.PutValue("MaxStaff", m_iMaxStaff);
    data.PutValue("NumStaff", m_iNumStaff);
    data.PutValue("Wages", m_fWagePerStaff);
    data.PutValue("LastMonthProfit", m_iLastMonthProfit);
    data.PutValue("NewMonthProfit", m_iNewMonthProfit);
    data.PutValue("TotalProfit", m_iTotalProfit);
    return true;
}

bool AStaffController::Deserialise(ASaveData& data)
{
    data.GetValue("MinStaff", m_iMinStaff);
    data.GetValue("MaxStaff", m_iMaxStaff);
    data.GetValue("NumStaff", m_iNumStaff);
    data.GetValue("Wages", m_fWagePerStaff);
    data.GetValue("LastMonthProfit", m_iLastMonthProfit);
    data.GetValue("NewMonthProfit", m_iNewMonthProfit);
    data.GetValue("TotalProfit", m_iTotalProfit);
    return true;
}
