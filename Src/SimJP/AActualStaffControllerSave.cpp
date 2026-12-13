// AActualStaffController: saving.
#include "AActualStaffController.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AActualStaffController::Serialise(ASaveData& data)
{
    AStaffController::Serialise(data);
    // The saved "NumStaff" is the number of staff slots.
    int staffSlots = m_iMaxStaff;
    data.PutValue("NumStaff", staffSlots);
    g_84c3e0->SerialiseUnitProxyArray(data, m_aoStaff, staffSlots);
    return true;
}
