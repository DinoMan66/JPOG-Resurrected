// AUnitSelection: the player's currently selected unit.
#include "AUnitSelection.h"
#include "TNewDelete.h"


TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitSelection)

void AUnitSelection::EnableCallouts(bool enable)
{
    m_bCalloutsEnabled = enable;
    m_iNumActiveCallouts = 0;
}
















AUnit* AUnitSelection::GetSelectedUnit()
{
    if (m_pSelectedUnit != 0 && m_pSelectedUnit->m_pUnit != 0 && (m_pSelectedUnit->m_pUnit->GetUnitFlags() & AUnit::UNITFLAG_DYING) == 0)
    {
        return m_pSelectedUnit->m_pUnit;
    }
    return 0;
}

void AUnitSelection::GetSelectedUnit(Toshi::TManagedPtr<AUnitProxy>& unit)
{
    unit = m_pSelectedUnit;
}

void AUnitSelection::SetSelectionType(UnitSelectionType type)
{
    m_eSelectionType = type;
    UpdateSelectionListeners();
}

void AUnitSelection::SelectUnit(GetUnitFunction getUnit, int direction)
{
    AUnit* current = m_pSelectedUnit == 0 ? 0 : m_pSelectedUnit->m_pUnit;
    if (current != 0)
    {
        AUnit* next = getUnit(current, direction);
        if (next != 0)
        {
            SetSelectedUnit(next);
        }
    }
}

void AUnitSelection::OnDeactivate()
{
    TTask::OnDeactivate();
}

void AUnitSelection::OnActivate()
{
    TTask::OnActivate();
}

void AUnitSelection::UpdateSelectionListeners()
{
    UnitSelectionEvent event(m_pSelectedUnit, m_eSelectionType, m_oSelectionColour);
    m_oUnitSelectionEmitter.Throw(event);
}

void AUnitSelection::UpdateTargetListeners()
{
    UnitSelectionEvent event(m_pTargetedUnit, m_eTargetType, m_oTargetColour);
    m_oUnitTargetEmitter.Throw(event);
}
