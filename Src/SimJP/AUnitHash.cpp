// AUnitHash: a grid of units for finding neighbours.
#include "AUnitHash.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitHash)

const unsigned int AUnitHash::GetTimeStamp() const
{
    return g_83da40;
}

const int AUnitHash::HashMapY(int value)
{
    return value & 0x3F;
}

const int AUnitHash::HashMapX(int value)
{
    return value & 0x3F;
}

void AUnitHash::UnitHashCompareExplicitR(Toshi::TTask* task)
{
}

bool __stdcall AUnitHash::AllUnitsValid(AUnit*)
{
    return true;
}
