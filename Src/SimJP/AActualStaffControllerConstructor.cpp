// AActualStaffController: construction.
#include "AActualStaffController.h"
#include "TNewDelete.h"

AActualStaffController::AActualStaffController()
    : m_pList(0)
    , m_aoStaff(0)
    , m_iStaffType(0)
    , m_unk50(false)
{
}

void AActualStaffController::OnPostCreate()
{
    int numStaff = m_iNumStaff;
    for (int i = 0; i < numStaff; i++)
    {
        StaffHireAux(i);
    }
}
