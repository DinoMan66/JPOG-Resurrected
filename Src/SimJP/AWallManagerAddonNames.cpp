// AWallManager: the settings name of each thing that fits into a wall.
#include "AUnitManager.h"
#include "AWallManager.h"

AUnitFactoryUnitType* AWallManager::GetTypeInfoForAddon(WALLADDON_TYPE type)
{
    return AUnitManager::GetUnitManager()->GetUnitType(GetIniNameForAddon(type));
}
