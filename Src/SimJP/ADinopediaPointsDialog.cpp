// ADinopediaPointsDialog (SimJP.exe)
#include "ADialogClasses.h"

bool ADinopediaPointsDialog::OnDeactivate()
{
    return true;
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaPointsDialog::GetType() const
{
    return (ADinopediaDialog::DINOPEDIA_TYPE)0;
}

ADinopediaPointsDialog::~ADinopediaPointsDialog()
{
}
