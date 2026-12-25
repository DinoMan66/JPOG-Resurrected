// ADinopediaDNADialog: a dinopedia page.
#include "ADinopediaDNADialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaDNADialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaDNADialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}

bool ADinopediaDNADialog::OnDeactivate()
{
    return ADinopediaTextDialog::OnDeactivate();
}

bool ADinopediaDNADialog::OnActivate()
{
    return ADinopediaTextDialog::OnActivate();
}
