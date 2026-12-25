// AUnitTraits (SimJP.exe)
#ifndef AUNITTRAITS_H
#define AUNITTRAITS_H

// which table of trait names: 0 the unit's own (9 names), 2 the active unit's (14 names)
enum ETRAIT_TYPES
{
};

class AUnitTraits
{

public:
    AUnitTraits& operator=(AUnitTraits const&);
    static const char* __stdcall GetTraitString(unsigned int trait);
    static const char* __stdcall GetTraitStringDirect(ETRAIT_TYPES type, unsigned int index);
};

#endif
