// ADialogToggleField: a dialog field with two states.
#include "ADialogToggleField.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADialogToggleField)

void ADialogToggleField::Update(AUnit* unit)
{
}

bool ADialogToggleField::Deserialise(char const* name, PProperties const* properties)
{
    return ADialogField::Deserialise(name, properties);
}
