// AUnitDialog: a dialog about one unit.
#include "AUnitDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitDialog)

AUnitFactoryUnitType* AUnitDialog::GetUnitType()
{
    return m_pUnitType;
}

AUnit* AUnitDialog::GetAttachedUnit()
{
    if (m_pAttachedUnit != 0)
    {
        return m_pAttachedUnit->m_pUnit;
    ;}
    return 0;
}

bool AUnitDialog::OnDeactivate()
{
    return AGameDialog::OnDeactivate();
}

bool AUnitDialog::OnActivate()
{
    return AGameDialog::OnActivate();
}

bool AUnitDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

void AUnitDialog::DetachUnit()
{
    m_pAttachedUnit = 0;
}
