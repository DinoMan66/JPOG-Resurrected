// ABuildPlacementState: what can be placed only once.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ABuildPlacementState.h"
#include "AUnitBuilding.h"
#include "TTerrainInterface.h"
#include "AUnitManager.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

bool ABuildPlacementState::DoRemoveState()
{
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(Toshi::TSystem::GetCStringPool()->Get(m_pPlacement->m_oUnitName.GetString(0)));
    if (type->m_iNumUnitsAllowed > 0 && static_cast<int>(type->m_uiNumUnits) >= type->m_iNumUnitsAllowed)
    {
        return true;
    }
    int placeOnce = 0;
    static Toshi::TPCString s_sPlaceOnce = Toshi::TSystem::GetCStringPool()->Get("PlaceOnce");
    static Toshi::TPCString s_sUnitSpecific = Toshi::TSystem::GetCStringPool()->Get("UnitSpecific");
    if (type->GetUnitAttribute(placeOnce, s_sPlaceOnce, s_sUnitSpecific) && placeOnce == 1)
    {
        return true;
    }
    return false;
}
