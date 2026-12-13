// AWallManager: the settings name of each thing that fits into a wall.
#include "AWallManager.h"

const char* AWallManager::GetIniNameForAddon(WALLADDON_TYPE type)
{
    switch (type)
    {
    case WALLADDON_GATE:
        return "gate";
    case WALLADDON_VENT:
        return "vent";
    case WALLADDON_HATCH:
        return "hatch";
    case WALLADDON_SAFARI:
        return "safari";
    }
    return "";
}
