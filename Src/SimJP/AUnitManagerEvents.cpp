// AUnitManager: events of the units.
#include "AUnitManager.h"
#include "AUnit.h"
#include "ASaveData.h"

void AUnitManager::ThrowActionEvent(AActionValues::AActionTypes action, const AUnit* unit, const AUnit* target)
{
    AUnitActionEvent event(action, unit, target);
    m_oUnitActionEmitter.Throw(event);
}
