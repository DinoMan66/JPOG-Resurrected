// AUnitSelectionHudElement: the HUD component that shows it.
#include "AUnitSelectionHudElement.h"

void AUnitSelectionHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x800) != 0);
}

bool AUnitSelectionHudElement::OnWorldRender(AUnitSelectionHudElement* element, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event)
{
    return element->OnWorldRender(viewport, event);
}
