// ADinopediaErasDialog: the dinopedia eras page.
#include "ADinopediaErasDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaErasDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaErasDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}
