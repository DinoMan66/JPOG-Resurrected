// AUnitTraits (SimJP.exe)
#include "AUnitTraits.h"

// The four tables of trait names; file statics of the original, not exported.
extern const char* g_83dba4[];
extern const char* g_83dbc8[];
extern const char* g_83dbf0[];
extern const char* g_83db40[];

AUnitTraits& AUnitTraits::operator=(AUnitTraits const&)
{
    return *this;
}

const char* AUnitTraits::GetTraitStringDirect(ETRAIT_TYPES type, unsigned int index)
{
    switch (type)
    {
    case 0:
        return g_83dba4[index];
    case 1:
        return g_83dbc8[index];
    case 2:
        return g_83dbf0[index];
    case 3:
        return g_83db40[index];
    }
    return g_83dba4[0];
}

// One numbering for all four tables: unit traits first, then visible (from 9), active (from 19) and dinosaur (from 33).
const char* AUnitTraits::GetTraitString(unsigned int trait)
{
    if (trait < 9)
    {
        return g_83dba4[trait];
    }
    if (trait < 19)
    {
        return g_83dbc8[trait - 9];
    }
    if (trait < 33)
    {
        return g_83dbf0[trait - 19];
    }
    if (trait < 51)
    {
        return g_83db40[trait - 33];
    }
    return g_83dba4[0];
}
