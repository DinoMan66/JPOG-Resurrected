// AActualStaffController: saving.
#include "AActualStaffController.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AActualStaffControllerList.h"
#include "AUnitStaff.h"

extern AUnitManager* g_84c3e0;

bool AActualStaffController::Serialise(ASaveData& data)
{
    AStaffController::Serialise(data);
    // The saved "NumStaff" is the number of staff slots.
    int staffSlots = m_iMaxStaff;
    data.PutValue("NumStaff", staffSlots);
    g_84c3e0->SerialiseUnitProxyArray(data, m_aoStaff, m_iMaxStaff);
    return true;
}

void AActualStaffController::StaffFireAux(int index, int last)
{
    m_unk50 = 4;
    AUnitStaff* staff = static_cast<AUnitStaff*>(AUnit::GetUnitFromProxy(m_aoStaff[index]));
    if (staff)
    {
        staff->StaffFiredByDepot();
    }
    m_aoStaff[index] = m_aoStaff[last];
    m_aoStaff[last] = 0;
    m_pList->StaffRemoved();
}
