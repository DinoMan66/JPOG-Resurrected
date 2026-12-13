// ADinopediaTextDialog: a dinopedia page of text.
#include "ADinopediaTextDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinopediaTextDialog)

void ADinopediaTextDialog::HandleDown()
{
    NextPage();
}

void ADinopediaTextDialog::HandleUp()
{
    PrevPage();
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaTextDialog::GetType() const
{
    return (DINOPEDIA_TYPE)0;
}
