// ASafariSteer: the values that the unit files hold for the jeeps.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASafariSteer.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

void ASafariSteer::LoadUnitSpecificData()
{
    AUnitFactoryUnitType* type = m_pUnitProxy->m_pUnit->m_pTypeInfo;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = pool->Get("UnitSpecific");
    type->GetUnitAttribute(sm_fStopAndWaitTime, pool->Get("StopAndWaitTime"), section);
    type->GetUnitAttribute(sm_fMinimumHornWaitTime, pool->Get("MinHornDelta"), section);
    type->GetUnitAttribute(sm_fMinimumHornWaitTimeTolerance, pool->Get("MinHornDeltaTolerance"), section);
}
