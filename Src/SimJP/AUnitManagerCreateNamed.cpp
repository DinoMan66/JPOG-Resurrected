// AUnitManager: making a unit from the name of its type.
#include "AUnitManager.h"
#include "AUnit.h"
#include "TSystem.h"

AUnit* AUnitManager::CreateUnit(const char* typeName, const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    return CreateUnit(Toshi::TSystem::GetCStringPool()->Get(typeName), position, direction);
}
