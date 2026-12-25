// ABuildPreviewPopup: the panel of the building that is about to be placed.
#include "ABuildPreviewPopup.h"

ABuildPreviewPopup::ABuildPreviewPopup(const char* name)
    : AGameDialog(name, static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Initialise();
}

ABuildPreviewPopup::ABuildPreviewPopup()
    : AGameDialog("BuildingInfoPanel", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Initialise();
}
