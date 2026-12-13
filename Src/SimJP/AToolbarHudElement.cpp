// AToolbarHudElement: the toolbar of the HUD.
#include "AToolbarHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AToolbarHudElement)

PGUIMenuBar* AToolbarHudElement::GetMenuBar()
{
    return m_pMenuBar;
}

void AToolbarHudElement::Imp_UpdateAesthetics(float deltaTime)
{
}

Toshi::TListener<AToolbarHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& AToolbarHudElement::GetUnitSelectionListener()
{
    return m_oUnitSelectionListener;
}
