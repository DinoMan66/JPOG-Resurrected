// AUnitFood: destruction.
#include "AUnitFood.h"
#include "AFoodDispComp.h"

AUnitFood::~AUnitFood()
{
}

void AUnitFood::OnDestroy()
{
    if (m_pDispenserOwner != 0 && m_pDispenserOwner->GetUnit())
    {
        static_cast<AFoodDispComp*>(static_cast<AVisibleUnit*>(m_pDispenserOwner->GetUnit())->GetComponent(AFoodDispComp::m_sClass))->SpawnedUnitHasDied();
    }
    AActiveUnit::OnDestroy();
}
