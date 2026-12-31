// AWeatherManager: forcing a weather change, the season, and tearing a weather type down.
#include "AWeatherManager.h"
#include "AParkTime.h"
#include "AApplication.h"
#include "ARenderer.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AWeatherManager::SetWeather(WEATHERTYPE weather)
{
    m_eNextWeather = weather;
    m_fNextWeatherTime = m_fCurWeatherTime;
    m_bWeatherChanged = true;
    OnUpdate(0.1f);
}

AWeatherManager::WEATHERSEASON AWeatherManager::GetSeason(float time)
{
    AParkTime* parkTime = g_850054;
    int month = 0;
    unsigned int year = 0;
    float totalTime = parkTime->GetTotalParkTime() + time;
    parkTime->ConvertTimeToDate(totalTime, month, year);

    if (month >= 5 && month <= 10)
        return SEASON_WET;
    return SEASON_DRY;
}

void AWeatherManager::DeinitWeather(WEATHERTYPE weather)
{
    switch (weather)
    {
    case WEATHER_NORMAL:
        DeinitNormal();
        break;
    case WEATHER_LIGHTRAIN:
        DeinitLightRain();
        break;
    case WEATHER_HEAVYRAIN:
        DeinitHeavyRain();
        break;
    case WEATHER_TORNADO:
        DeinitTornado();
        break;
    case WEATHER_HEATWAVE:
        DeinitHeatwave();
        break;
    }
}

void AWeatherManager::ResetModiferVars()
{
    m_fDinoThirstModifier = 1.0f;
    m_fDinoFatigueModifier = 1.0f;
    m_fDinoRageTimeModifier = 1.0f;
    m_fCleanerSpeedModifier = 1.0f;
    m_fHelicopterSpeedModifier = 1.0f;
    m_iVisitorSatOffset = 0;
    m_fVisitorThirstModifier = 1.0f;
    m_fVisitorFatigueModifier = 1.0f;
}

void AWeatherManager::SetBackGroundColour(const Toshi::TVector3& colour)
{
    Toshi::TVector3 scaled;
    scaled.Multiply(colour, 255.0f);
    g_oTheApp.GetRootTask()->GetARenderer()->SetBackgroundColour(static_cast<unsigned char>(scaled.x), static_cast<unsigned char>(scaled.y),
                                                               static_cast<unsigned char>(scaled.z));
}
