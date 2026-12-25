// AUnitManager: searching for units near a point.
#include "AUnitManager.h"

AProxUnit* AUnitManager::VicinityHashCompare(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags, const bool explicitSearch, bool(__stdcall* filter)(AUnit*))
{
    return m_oUnitHash.VicinityHashCompare(position, radius, index, all, flags, explicitSearch, filter);
}
