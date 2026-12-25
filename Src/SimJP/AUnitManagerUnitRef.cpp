// AUnitManager: handing out a lasting reference to a unit.
#include "AUnitManager.h"
#include "AUnit.h"

void AUnitManager::GetPersistantUnitRef(const AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    proxy = unit.m_oProxy;
}

void AUnitManager::GetPersistantUnitRef(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    proxy = unit.m_oProxy;
}
