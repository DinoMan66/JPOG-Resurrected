// AUnitSelection: the colours by name.
#include "AUnitSelection.h"
#include "AUnit.h"

void AUnitSelection::SetTargetColour(UnitSelectionColour colour)
{
    SetTargetColour(m_afSelectionColour[colour][0], m_afSelectionColour[colour][1], m_afSelectionColour[colour][2], m_afSelectionColour[colour][3]);
}

void AUnitSelection::SetSelectionColour(UnitSelectionColour colour)
{
    SetSelectionColour(m_afSelectionColour[colour][0], m_afSelectionColour[colour][1], m_afSelectionColour[colour][2], m_afSelectionColour[colour][3]);
}

bool AUnitSelection::OnUpdate(float deltaTime)
{
    m_fTime += deltaTime;
    if (m_pSelectedUnit.Get())
    {
        AUnit* unit = m_pSelectedUnit->GetUnit();
        if (unit == 0 || (unit->GetUnitFlags() & AUnit::UNITFLAG_DYING))
        {
            SetSelectedUnit(0);
        }
    }
    return true;
}
