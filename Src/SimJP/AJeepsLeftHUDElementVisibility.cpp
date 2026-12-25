// AJeepsLeftHUDElement: the HUD component that shows it.
#include "AJeepsLeftHUDElement.h"

void AJeepsLeftHUDElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x20000) != 0);
}
