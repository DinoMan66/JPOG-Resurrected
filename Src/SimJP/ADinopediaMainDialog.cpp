// ADinopediaMainDialog: the first page of the dinopedia.
#include "ADinopediaMainDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaMainDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaMainDialog::GetType() const
{
    return DINOPEDIA_TYPE_1;
}
