// ASteer: takes over from another steering object.
#include "ASteer.h"
#include "AUnit.h"
#include "AUnitManager.h"

bool ASteer::Create(ASteer& other, int lod)
{
    ValidateLOD(lod);
    m_pUnitProxy = other.m_pUnitProxy->GetUnit()->m_oProxy;
    m_fSpeedModifier = other.m_fSpeedModifier;
    return Imp_Create(other, lod);
}
