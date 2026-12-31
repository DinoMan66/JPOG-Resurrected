// AUnitHatcheryDialog: the names of numbers. The TLString destructor is a call in this file.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "UnitsClasses.h"
#include "PPropertyValue.h"
#include "TSystem.h"

void AUnitHatcheryDialog::TranslateNumber(const PPropertyValue& number, PPropertyValue& name)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    int value = number.GetInteger();
    if (value != -1)
    {
        name = sm_aoNumberNames[value];
    }
    else
    {
        name = locale->Get(0x800);
    }
}
