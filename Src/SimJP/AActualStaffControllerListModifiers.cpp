// AActualStaffControllerList: how much each controller wants a job.
#include "AActualStaffControllerList.h"
#include "AActualStaffController.h"

void AActualStaffControllerList::SetServiceTargetPriorityModifiers(AServiceTarget* target)
{
    for (int i = 0; i < m_iMaxControllers; i++)
    {
        if (m_apControllers[i])
        {
            if (target->IsUnitTarget())
            {
                AUnit* unit = target->GetUnit();
                if (unit)
                {
                    // the result is not used: every controller gets the same modifier
                    CalculatePriorityModifier(m_apControllers[i], unit);
                }
            }
            target->SetPriorityModifier(i, 1.0f);
        }
    }
}
