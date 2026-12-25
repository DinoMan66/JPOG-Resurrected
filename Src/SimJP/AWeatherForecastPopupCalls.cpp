// AWeatherForecastPopup: small functions.
#include "ADialogClasses.h"
#include "AWeatherManager.h"
#include "AParkManager.h"

void AWeatherForecastPopup::UpdateAllLabels()
{
    AWeatherManager* weatherManager = AParkManager::GetWeatherManager();
    m_eShownWeather = weatherManager->GetCurrentWeather();
    m_aForecasts[0].f5869e0(m_eShownWeather, weatherManager->m_fCurrentTemperature, weatherManager->GetMonth(weatherManager->m_fCurWeatherTime));
    m_aForecasts[1].f5869e0(weatherManager->m_eNextWeather, weatherManager->m_fNextTemperature, weatherManager->GetMonth(weatherManager->m_fNextWeatherTime));
    m_aForecasts[2].f5869e0(weatherManager->m_eNextNextWeather, weatherManager->m_fNextNextTemperature,
                            weatherManager->GetMonth(weatherManager->m_fNextWeatherTime + weatherManager->m_fWeatherDuration));
}
