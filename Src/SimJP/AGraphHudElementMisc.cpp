// AGraphHudElement: the graph hides itself after it is set up.
#include "AGraphHudElement.h"

void AGraphHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents)
{
    SetEnabled(true);
}

bool AGraphHudElement::Init()
{
    CreateTexture();
    SetVisible(true);
    return true;
}
