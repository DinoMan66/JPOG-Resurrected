// AMinimap: the HUD component that shows it.
#include "AMinimap.h"

void AMinimap::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x1000) != 0);
}
