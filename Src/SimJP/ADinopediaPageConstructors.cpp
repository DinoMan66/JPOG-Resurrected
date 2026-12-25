// ADinopediaPageConstructors (SimJP.exe): constructors of Dinopedia pages that only name themselves.
// Own translation unit: each class's CreateObject calls its constructor out of line.
#include "ADialogClasses.h"
#include "ADinopediaSizeDialog.h"
#include "ADinopediaSpeciesDialog.h"

ADinopediaPointsDialog::ADinopediaPointsDialog(const char* name) : ADinopediaDialog(name)
{
}

ADinopediaPointsDialog::ADinopediaPointsDialog() : ADinopediaDialog("ADinopediaPointsDialog")
{
}

ADinopediaSizeDialog::ADinopediaSizeDialog() : ADinopediaDialog("ADinopediaSizeDialog")
{
}

ADinopediaSpeciesDialog::ADinopediaSpeciesDialog() : ADinopediaDialog("ADinopediaSpeciesDialog")
{
}
