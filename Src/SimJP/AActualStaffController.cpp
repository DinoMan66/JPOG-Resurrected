// AActualStaffController: the controller of one kind of staff.
#include "AActualStaffController.h"
#include "AActualStaffControllerList.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AActualStaffController)

bool AActualStaffController::HaveSeparatePriorities()
{
    return false;
}

float AActualStaffController::GetPriorityModifier(AUnit* unit)
{
    return 1.0f;
}

bool AActualStaffController::CanFireStaff()
{
    return AStaffController::CanFireStaff();
}

bool AActualStaffController::CanHireStaff()
{
    return AStaffController::CanHireStaff();
}

bool AActualStaffController::StaffRequestTask(AUnit& unit)
{
    return m_pList->StaffRequestTask(unit, m_iStaffType);
}

AUnitStaff* AActualStaffController::GetStaff(int index)
{
    if (!m_aoStaff[index])
        return NULL;
    return reinterpret_cast<AUnitStaff*>(m_aoStaff[index]->m_pUnit);
}
