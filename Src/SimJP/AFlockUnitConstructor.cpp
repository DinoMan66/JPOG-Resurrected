// AFlockUnit: construction.
#include "AFlock.h"
#include "AUnitManager.h"

AFlockUnit::AFlockUnit(unsigned int uid)
{
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(uid, m_oProxy);
}
