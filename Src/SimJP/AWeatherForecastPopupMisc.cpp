// AWeatherForecastPopup: the labels follow the weather.
#include "ADialogClasses.h"
#include "AParkManager.h"
#include "AWeatherManager.h"

bool AWeatherForecastPopup::OnUpdate(float deltaTime)
{
    if (m_eShownWeather != AParkManager::GetWeatherManager()->GetCurrentWeather())
    {
        UpdateAllLabels();
    }
    return AGameDialog::OnUpdate(deltaTime);
}
