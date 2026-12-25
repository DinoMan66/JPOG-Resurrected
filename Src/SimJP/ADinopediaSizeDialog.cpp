// ADinopediaSizeDialog: the dinopedia size page.
#include "ADinopediaSizeDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaSizeDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaSizeDialog::GetType() const
{
    return DINOPEDIA_TYPE_3;
}

bool ADinopediaSizeDialog::OnDeactivate()
{
    return ADinopediaDialog::OnDeactivate();
}
