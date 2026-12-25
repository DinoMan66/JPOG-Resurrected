// AHurtDrive: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AActiveUnit.h"
#include "AHurtDrive.h"
#include "TNewDelete.h"

float AHurtDrive::Need(const AActiveUnit& unit)
{
    if (unit.IsHurt())
        return 1.0f;
    return 0.0f;
}
