// AUnitDialog: the number of the unit.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitDialog.h"
#include "TNewDelete.h"
#include "ADialogField.h"
#include "AUnit.h"
#include "TSystem.h"
#include "PPropertyValue.h"

void AUnitDialog::UpdateIdentifierField(ADialogField* field, AUnit* unit)
{
    int count = unit->GetUnitCountIdentifier();
    int maximum = unit->GetUnitCountMaximum();
    Toshi::TWString text;
    text.Format(L"%i/%i", count, maximum);
    field->Update(PPropertyValue(Toshi::TSystem::GetWStringPool()->Get(text)), false, false);
}
