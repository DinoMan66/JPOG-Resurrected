// AUnitTypeList::AddUnitType(TClass), in a file of its own because the original calls Find out of line.
#include "AUnitTypeList.h"
#include "TNewDelete.h"

void AUnitTypeList::AddUnitType(const Toshi::TClass& unitClass)
{
    if (Find(unitClass) == ClassList::Iterator(m_oTypes.End()))
    {
        m_oTypes.InsertTail(new Toshi::TConstNodeWrapper<Toshi::TClass>(&unitClass));
    }
}
