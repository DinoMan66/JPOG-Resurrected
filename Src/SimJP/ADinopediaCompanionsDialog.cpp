// ADinopediaCompanionsDialog: the dinopedia companions page.
#include "ADinopediaCompanionsDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaCompanionsDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaCompanionsDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}
