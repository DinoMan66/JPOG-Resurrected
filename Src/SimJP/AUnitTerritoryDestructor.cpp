// AUnitTerritory: destruction. In a file of its own: the original calls the destructors of the list's entries out of line.
#include "AUnitTerritory.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

AUnitTerritory::~AUnitTerritory()
{
    AUnitManager::GetUnitManager()->RemoveTerritoryDecalUpdate(*this);
    m_oDecals.DeleteAll();
    m_oFactors.DeleteAll();
}
