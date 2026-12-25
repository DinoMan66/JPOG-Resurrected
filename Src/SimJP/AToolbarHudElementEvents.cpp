// AToolbarHudElement: the handler of the selection event, which calls SetSelectedUnit out of line.
#include "AToolbarHudElement.h"
#include "AUnit.h"

bool AToolbarHudElement::OnUnitSelection(AToolbarHudElement* element, AUnitSelection* selection, AUnitSelection::UnitSelectionEvent* event)
{
    element->SetSelectedUnit(event->m_oUnit);
    return true;
}
