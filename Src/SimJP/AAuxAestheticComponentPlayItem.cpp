// AAuxAestheticComponent: a unit is sent along a path of the building.
#include "AComponentClasses.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "AUnitBuilding.h"
#include "AUnitManager.h"

void AAuxAestheticComponent::PlayItem(APlayItem* item)
{
    m_fLastPlayCheck = AParkManager::GetParkTime()->GetTotalParkTime();
    if (item->m_oUnitType->IsEmpty())
    {
        return;
    }
    AUnit* unit = AUnitManager::GetUnitManager()->CreateUnit(item->m_oUnitType, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSX);
    if (!static_cast<AUnitBuilding*>(m_pOwner->GetUnit())->UnitEnterBuildingNetworkPath(*unit, static_cast<AInteriorNetworkNames::NetworkTypes>(6), item->m_iPathNum))
    {
        AUnitManager::GetUnitManager()->DestroyUnit(unit);
    }
}
