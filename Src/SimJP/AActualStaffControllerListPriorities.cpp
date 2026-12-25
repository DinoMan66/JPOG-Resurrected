// AActualStaffControllerList: priorities of the jobs.
#include "AActualStaffControllerList.h"
#include "AActualStaffController.h"
#include "AUnitStaff.h"
#include "TNewDelete.h"

AServiceTarget* AActualStaffControllerList::AddServiceTarget(AUnit* unit, AServiceTarget::TargetType type)
{
    int priority = CalculateBasePriority(unit, type);
    AServiceTarget* target;
    if (m_bCleaners == true)
    {
        target = new AServiceTarget(unit, type, priority, m_iMaxControllers);
        SetServiceTargetPriorityModifiers(target);
    }
    else
    {
        target = new AServiceTarget(unit, type, priority, 0);
    }
    m_oServiceTargets.InsertTail(target);
    return target;
}

void AActualStaffControllerList::ServiceTargetRemoved(AServiceTarget* target)
{
    for (int i = 0; i < m_iMaxControllers; i++)
    {
        if (m_apControllers[i])
        {
            int numStaff = m_apControllers[i]->GetNumStaff();
            for (int j = 0; j < numStaff; j++)
            {
                AUnitStaff* staff = m_apControllers[i]->GetStaff(j);
                if (staff && target == staff->GetCurrentServiceTarget())
                {
                    staff->OrdersBroken();
                }
            }
        }
    }
}
