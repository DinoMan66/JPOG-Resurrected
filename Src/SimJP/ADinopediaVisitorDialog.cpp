// ADinopediaVisitorDialog: the dinopedia visitor page.
#include "ADinopediaVisitorDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaVisitorDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaVisitorDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}
