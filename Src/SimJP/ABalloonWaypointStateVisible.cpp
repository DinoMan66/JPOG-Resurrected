// ABalloonWaypointState: showing and hiding the waypoints.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "AUnitManager.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

void ABalloonWaypointState::SetAllWaypointsVisible(bool visible)
{
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    Toshi::TPCString typeName = Toshi::TSystem::GetCStringPool()->Get("waypoint");
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
    {
        if (it.Get() && it->GetTypeInfo()->GetTypeName() == typeName && !it->IsDying())
        {
            static_cast<AVisibleUnit*>(it.Get())->SetVisible(visible);
        }
    }
}
