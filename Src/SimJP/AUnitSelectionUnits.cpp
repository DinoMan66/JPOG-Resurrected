// AUnitSelection: the selected and the targeted unit.
#include "AUnitSelection.h"
#include "ATarget.h"
#include "TCString.h"
#include "AUnitManager.h"
#include "AUnitHash.h"
#include "ASteer.h"

void AUnitSelection::SetSelectedUnit(const AUnit* unit)
{
    if (unit)
    {
        m_pSelectedUnit = unit->m_oProxy;
    }
    else
    {
        m_pSelectedUnit = 0;
    }
    UpdateSelectionListeners();
}

void AUnitSelection::SetTargetedUnit(const AUnit* unit)
{
    if (unit)
    {
        m_pTargetedUnit = unit->m_oProxy;
    }
    else
    {
        m_pTargetedUnit = 0;
    }
    UpdateTargetListeners();
}

AUnit* AUnitSelection::GetUnitNearest(AUnit* unit, int direction)
{
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    unsigned int selected = 0;
    if (unitManager == 0)
    {
        return 0;
    }
    unsigned int count = 0;
    Toshi::TVector3 position = unit->GetSteer().GetPosition();
    AProxUnit* units = unitManager->VicinityHashCompare(position, ATarget::scm_fUnitCompareRadius, count, false, 0x14, false, 0);
    Toshi::TCString name;
    if (count <= 1)
    {
        return unit;
    }
    unsigned int i;
    for (i = 0; i < count; i++)
    {
        if (units[i].m_pUnit == unit)
        {
            selected = i;
            break;
        }
        if (i == count - 1)
        {
            return unit;
        }
    }
    for (i = (i + direction + count) % count; i != selected; i = (i + direction + count) % count)
    {
        if (units[i].m_pUnit->IsSelectable())
        {
            return units[i].m_pUnit;
        }
    }
    return unit;
}
