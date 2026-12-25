// ADinopediaSecurityMeasuresDialog (SimJP.exe)
#include "ADialogClasses.h"
#include "TNewDelete.h"

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaSecurityMeasuresDialog::GetType() const
{
    return ADinopediaDialog::DINOPEDIA_TYPE_4;
}

Toshi::TObject* __stdcall ADinopediaSecurityMeasuresDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaSecurityMeasuresDialog;
}

Toshi::TObject* __stdcall ADinopediaSecurityMeasuresDialog::CreateObject()
{
    return new ADinopediaSecurityMeasuresDialog;
}
