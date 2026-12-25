// ADialogField: one field of a dialog about a unit.
#include "ADialogField.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADialogField)

AGameDialog* ADialogField::GetDialog() const
{
    return m_pDialog;
}

void ADialogField::Update(AUnit* unit)
{
}

void ADialogField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
}
