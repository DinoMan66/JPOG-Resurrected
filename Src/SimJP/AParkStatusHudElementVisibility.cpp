// AParkStatusHudElement: the HUD component that shows it.
#include "AParkStatusHudElement.h"

void AParkStatusHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x10000) != 0);
}
