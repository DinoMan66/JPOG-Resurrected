// AUnitAesthetic (SimJP.exe): the look of a unit.
#ifndef AUNITAESTHETIC_H
#define AUNITAESTHETIC_H
#include "AActiveUnit.h"
#include "TObject.h"
#include "AUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitAesthetic : public AVisibleUnit
{
    TOSHI_DECLARE_CLASS(AUnitAesthetic)

public:
    virtual void UnitHasExitedBuilding(AUnit& unit, AUnit::LeaveBuildingReason reason);

public:
    AUnitAesthetic();
    virtual ~AUnitAesthetic();
};

#endif
