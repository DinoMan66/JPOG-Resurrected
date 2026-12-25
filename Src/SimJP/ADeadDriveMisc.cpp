// ADeadDrive: only a dead unit has it.
#include "ADeadDrive.h"
#include "AActiveUnit.h"

float ADeadDrive::Avail(const AActiveUnit& unit)
{
    if (unit.IsUnitDead() == true)
    {
        return 1.0f;
    }
    return 0.0f;
}
