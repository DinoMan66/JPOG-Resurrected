// AStressDrive: a rampage is full stress.
#include "AStressDrive.h"
#include "AActiveUnit.h"

float AStressDrive::Need(const AActiveUnit& unit)
{
    if (unit.m_uiActiveFlags & 0x1000000)
    {
        return 1.0f;
    }
    return unit.GetVar(7);
}
