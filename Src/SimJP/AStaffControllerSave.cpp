// AStaffController: saving and loading.
#include "AStaffController.h"
#include "ASaveData.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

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

bool __stdcall AStaffController::OnFireConfirm(AStaffController* controller, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        int last = controller->m_iNumStaff - 1;
        if (controller->m_iNumStaff > controller->m_iMinStaff)
        {
            controller->m_iNumStaff = last;
            controller->StaffFireAux(last, last);
        }
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}
