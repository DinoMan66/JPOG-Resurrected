// AWeatherForecastPopup: a forecast is part of the HUD.
#include "ADialogClasses.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"

bool AWeatherForecastPopup::OnActivate()
{
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(8));
    UpdateAllLabels();
    return AGameDialog::OnActivate();
}
