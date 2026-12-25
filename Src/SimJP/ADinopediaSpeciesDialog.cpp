// ADinopediaSpeciesDialog: a dinopedia page.
#include "ADinopediaSpeciesListDialog.h"
#include "ADinopediaSpeciesDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaSpeciesDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaSpeciesDialog::GetType() const
{
    return DINOPEDIA_TYPE_3;
}

bool ADinopediaSpeciesDialog::OnUpdate(float deltaTime)
{
    return true;
}

bool ADinopediaSpeciesDialog::OnDeactivate()
{
    ADinopediaSpeciesListDialog::UnloadNotes();
    return true;
}
