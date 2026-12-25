// ATerritoryDecalUpdate: the update of a territory marking.
#include "ATerritoryDecalUpdate.h"

bool ATerritoryDecalUpdate::IsTerritory(const AUnitTerritory& territory)
{
    if (m_pTerritory == &territory)
    {
        return true;
    }
    return false;
}
