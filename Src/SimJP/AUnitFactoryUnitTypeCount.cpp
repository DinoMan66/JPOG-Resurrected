// AUnitFactoryUnitType: numbering the units of the type again.
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"

void AUnitFactoryUnitType::ReassignUnitCountIdentifiers()
{
    unsigned int identifier = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && it->GetTypeInfo() == this)
        {
            it->SetUnitCountIdentifier(++identifier);
        }
    }
}
