// AUnitManager: the lists of units by drive and by type.
#include "AUnitManager.h"
#include "AUnit.h"
#include "TNewDelete.h"

void AUnitManager::AttemptFastLookupInsert(AUnit& unit)
{
    for (int i = 0; i < 26; i++)
    {
        unit.DoesSatisfyDrive(i);
    }
}

void AUnitManager::AttemptFastLookupRemove(AUnit& unit)
{
    for (int i = 0; i < 26; i++)
    {
        unsigned char drive = i;
        if (unit.DoesSatisfyDrive(drive))
        {
            FastLookupRemove(unit, drive);
        }
    }
}

void AUnitManager::InsertTypeLookup(AUnit& unit)
{
    Toshi::TManagedPtr<AUnitProxy> proxy;
    m_oUIDMap.Retrieve(unit.GetUID(), proxy);
    if (unit.GetUnitFlags() & 0x800)
    {
        m_aTypeLookupLists[UNITLIST_DINOSAURS].InsertTail(new AUnitProxyNode(proxy));
    }
    else if (unit.GetUnitFlags() & 0x8000)
    {
        m_aTypeLookupLists[UNITLIST_VISITORS].InsertTail(new AUnitProxyNode(proxy));
    }
}
