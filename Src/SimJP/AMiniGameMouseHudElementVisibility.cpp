// AMiniGameMouseHudElement: the HUD component that shows it.
#include "AMiniGameState.h"

void AMiniGameMouseHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x20000) != 0);
}

Toshi::TObject* __stdcall AMiniGameMouseHudElement::CreateObject()
{
    return new AMiniGameMouseHudElement;
}
