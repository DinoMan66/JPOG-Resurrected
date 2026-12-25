// ADinopediaSecurityDialog: the dinopedia security page.
#include "ADinopediaSecurityDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaSecurityDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaSecurityDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}
