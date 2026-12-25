// AServiceTarget: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AServiceTarget.h"
#include "TNewDelete.h"

bool AServiceTarget::IsValid() const
{
    return GetUnit() != 0;
}
