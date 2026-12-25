// APriceTagHudElement: the HUD component that shows it.
#include "APriceTagHudElement.h"

void APriceTagHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x1) != 0);
}
