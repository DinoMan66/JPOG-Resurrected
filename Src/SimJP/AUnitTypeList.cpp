// AUnitTypeList (SimJP.exe): the kinds of unit that have been seen.
#include "AUnit.h"
#include "ARegisteredClasses.h"

void AUnitTypeList::AddUnitType(const AUnit& unit)
{
    AddUnitType(unit.GetClass());
}
