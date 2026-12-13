// ADinopediaPopularityDialog: the dinopedia popularity page.
#include "ADinopediaPopularityDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinopediaPopularityDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaPopularityDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}

void ADinopediaPopularityDialog::HandleDown()
{
    NextPage();
}

void ADinopediaPopularityDialog::HandleUp()
{
    PrevPage();
}
