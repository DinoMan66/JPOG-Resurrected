// AActualStaffController: the controller of one kind of staff.
#include "AActualStaffController.h"
#include "AUnitStaff.h"
#include "AActualStaffControllerList.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AActualStaffController)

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

AUnitStaff* AActualStaffController::GetStaff(int index)
{
    return reinterpret_cast<AUnitStaff*>(m_aoStaff[index] == 0 ? 0 : m_aoStaff[index]->GetUnit());
}

bool AActualStaffController::StaffFireRef(AUnitStaff* staff)
{
    int count = m_iNumStaff;
    for (int i = 0; i < count; i++)
    {
        AUnit* unit = m_aoStaff[i] == 0 ? 0 : m_aoStaff[i]->GetUnit();
        if (unit == static_cast<AUnit*>(staff))
        {
            // never go below the minimum staff level
            if (count > m_iMinStaff)
            {
                count--;
                m_iNumStaff = count;
                StaffFireAux(i, count);
            }
            return true;
        }
    }
    return false;
}

bool AActualStaffController::CanJumpToStaff()
{
    bool canJump = false;
    for (int i = 0; i < m_iNumStaff; i++)
    {
        AUnit* unit = m_aoStaff[i] == 0 ? 0 : m_aoStaff[i]->GetUnit();
        if (unit && unit->IsSelectable())
        {
            canJump = true;
            break;
        }
    }
    return canJump;
}

void AActualStaffController::JumpToStaff()
{
    for (int i = 0; i < m_iNumStaff; i++)
    {
        AUnit* unit = m_aoStaff[i] == 0 ? 0 : m_aoStaff[i]->GetUnit();
        if (unit && unit->IsSelectable())
        {
            // jump to the first staff member that can be selected
            unit->TransferControlJumpToUnit();
            return;
        }
    }
}

// The last member of the staff takes the place of the one that is gone.
void AActualStaffController::StaffDestroyed(AUnitStaff* staff)
{
    for (int i = 0; i < m_iNumStaff; i++)
    {
        AUnit* unit = m_aoStaff[i] == 0 ? 0 : m_aoStaff[i]->GetUnit();
        if (unit == 0 || unit == staff)
        {
            m_iNumStaff--;
            m_aoStaff[i] = m_aoStaff[m_iNumStaff];
            m_aoStaff[m_iNumStaff] = 0;
            i--;
        }
    }
}

void AActualStaffController::StaffHireAux(int index)
{
    m_unk50 = 4;
    AUnit* unit = m_pList->CreateNewStaffAux(m_pList->GetController(m_iStaffType));
    m_aoStaff[index] = unit->m_oProxy;
    m_pList->StaffAdded();
}
