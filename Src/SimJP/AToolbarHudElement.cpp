// AToolbarHudElement: the toolbar of the HUD.
#include "AToolbarHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AToolbarHudElement)

void AToolbarHudElement::Imp_UpdateAesthetics(float deltaTime)
{
}

Toshi::TListener<AToolbarHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& AToolbarHudElement::GetUnitSelectionListener()
{
    return m_oUnitSelectionListener;
}
