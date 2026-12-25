// ADinopediaDietDialog: the dinopedia diet page.
#include "ADinopediaDietDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaDietDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaDietDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}
