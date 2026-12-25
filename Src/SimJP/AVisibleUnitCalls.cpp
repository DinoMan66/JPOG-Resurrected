// AVisibleUnit: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AUnitComponent.h"

void AVisibleUnit::OnPostCreate()
{
    AUnit::OnPostCreate();
    for (int i = 0; i < m_iNumComponents; i++)
    {
        GetComponent(i)->OnPostCreate();
    }
}
