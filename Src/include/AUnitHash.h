// AUnitHash (SimJP.exe): a grid of units for finding neighbours.
#ifndef AUNITHASH_H
#define AUNITHASH_H
#include "TObject.h"
#include "TVector.h"

class AProxUnit;
class AUnit;

namespace Toshi
{
class TTask;
}

extern unsigned int g_83da40;

using Toshi::TClass;
using Toshi::TObject;

class AUnitHash : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitHash)

public:
    const unsigned int GetTimeStamp() const;
    const int HashMapY(int value);
    const int HashMapX(int value);
    void UnitRelease(AUnit& unit);
    AProxUnit* VicinityHashCompare(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags, const bool explicitSearch, bool(__stdcall* filter)(AUnit*));
    AProxUnit* UnitHashCompare(AUnit& unit, unsigned int& index, bool all, unsigned int flags, bool(__stdcall* filter)(AUnit*));

private:
    void UnitHashCompareExplicitR(Toshi::TTask* task);

public:
    static bool __stdcall AllUnitsValid(AUnit* unit);
};

#endif
