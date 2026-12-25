// AUnitDialog: a dialog about one unit.
#include "AUnitDialog.h"
#include "TNewDelete.h"
#include "ADialogField.h"
#include "AUnit.h"
#include "TSystem.h"
#include "PPropertyValue.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitDialog)

AUnitFactoryUnitType* AUnitDialog::GetUnitType()
{
    return m_pUnitType;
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

bool AUnitDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x87:
        return true;
    }
    return AGameDialog::ProcessCommand(command, widget);
}
