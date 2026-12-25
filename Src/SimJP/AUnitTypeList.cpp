// AUnitTypeList (SimJP.exe): the kinds of unit that have been seen.
#include "AUnit.h"
#include "AUnitTypeList.h"
#include "TNewDelete.h"

// The list is not searched: the function only makes and deletes a node for the class and returns an
// iterator that points at nothing.
AUnitTypeList::ClassList::Iterator AUnitTypeList::Find(const Toshi::TClass& unitClass)
{
    ClassList::Iterator result(0);
    delete new Toshi::TConstNodeWrapper<Toshi::TClass>(&unitClass);
    return result;
}

void AUnitTypeList::AddUnitType(const AUnit& unit)
{
    AddUnitType(unit.GetClass());
}
