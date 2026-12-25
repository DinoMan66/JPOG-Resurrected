// ADialogCommandField: a dialog field that runs a command.
#include "ADialogCommandField.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADialogCommandField)

void ADialogCommandField::UpdateImpl(const PPropertyValue& value, bool visible, bool enabled)
{
}

bool ADialogCommandField::Deserialise(char const* name, PProperties const* properties)
{
    return ADialogField::Deserialise(name, properties);
}
