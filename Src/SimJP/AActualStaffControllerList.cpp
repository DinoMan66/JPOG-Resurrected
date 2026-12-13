// AActualStaffControllerList: the controllers of one kind of staff.
#include "AActualStaffControllerList.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AActualStaffControllerList)

int AActualStaffControllerList::NumTargetsRemaining() const
{
    return m_iTargetsRemaining;
}

int AActualStaffControllerList::GetTotalNumStaff()
{
    return m_iTotalNumStaff;
}

AActualStaffController* AActualStaffControllerList::GetController(int index)
{
    return m_apControllers[index];
}

int AActualStaffControllerList::GetMaxControllers()
{
    return m_iMaxControllers;
}

int AActualStaffControllerList::GetNumControllers()
{
    return m_iNumControllers;
}

void AActualStaffControllerList::Create()
{
}

void AActualStaffControllerList::StaffRemoved()
{
    m_iTotalNumStaff--;
}

void AActualStaffControllerList::StaffAdded()
{
    m_iTotalNumStaff++;
}

void AActualStaffControllerList::RemoveController(int index)
{
    m_apControllers[index] = NULL;
    m_iNumControllers--;
}

bool AActualStaffControllerList::ServiceTargetExists(AServiceTarget* target)
{
    return FindServiceTarget(target) != 0;
}
