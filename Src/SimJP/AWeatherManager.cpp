// AWeatherManager: weather, wind, rain and seasons of the park.
#include "AWeatherManager.h"
#include "AUnitManager.h"
#include "AEnvironmentManager.h"

extern AEnvironmentManager* g_85005c;

class ASimJPTerrain
{
public:
    __declspec(dllimport) static const Toshi::TVector3 s_vSunlight;
};
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AWeatherManager)

const ASky& AWeatherManager::GetSky()
{
    return *m_pSky;
}

void AWeatherManager::LockCurrentWeatherType(bool lock)
{
    m_bWeatherLocked = lock;
}

float AWeatherManager::GetWindStrengthInKPH()
{
    return m_fWindStrength;
}

const Toshi::TVector3& AWeatherManager::GetWindDir()
{
    return m_oWindDir;
}

float AWeatherManager::GetNextNextTemperature()
{
    return m_fNextNextTemperature;
}

float AWeatherManager::GetNextTemperature()
{
    return m_fNextTemperature;
}

int AWeatherManager::GetNextWeatherMonth()
{
    return GetMonth(m_fNextWeatherTime);
}

int AWeatherManager::GetCurWeatherMonth()
{
    return GetMonth(m_fCurWeatherTime);
}

int AWeatherManager::GetNextNextWeatherMonth()
{
    return GetMonth(m_fNextWeatherTime + m_fWeatherDuration);
}

AWeatherManager::WEATHERTYPE AWeatherManager::GetNextNextWeather()
{
    return m_eNextNextWeather;
}

AWeatherManager::WEATHERTYPE AWeatherManager::GetNextWeather()
{
    return m_eNextWeather;
}

AWeatherManager::WEATHERTYPE AWeatherManager::GetPreviousWeather()
{
    return m_ePreviousWeather;
}


float AWeatherManager::GetVisitorFatigueModifier()
{
    return m_fVisitorFatigueModifier;
}

float AWeatherManager::GetVisitorThirstModifier()
{
    return m_fVisitorThirstModifier;
}

int AWeatherManager::GetVisitorSatOffset()
{
    return m_iVisitorSatOffset;
}

float AWeatherManager::GetHelicopterSpeedModifier()
{
    return m_fHelicopterSpeedModifier;
}

float AWeatherManager::GetCleanerSpeedModifier()
{
    return m_fCleanerSpeedModifier;
}

float AWeatherManager::GetDinoRageTimeModifier()
{
    return m_fDinoRageTimeModifier;
}

float AWeatherManager::GetDinoFatigueModifier()
{
    return m_fDinoFatigueModifier;
}

float AWeatherManager::GetDinoThirstModifier()
{
    return m_fDinoThirstModifier;
}

void AWeatherManager::IncrementVisitorStats(int count, bool raining)
{
}

void AWeatherManager::UpdateHeatWave(float deltaTime, WEATHERFADE fade)
{
    UpdateTreeDensity(deltaTime, g_8c56bc, g_8c56c0, 1);
}

void AWeatherManager::UpdateTornado(float deltaTime, WEATHERFADE fade)
{
    UpdateLightning(deltaTime);
}

void AWeatherManager::UpdateNormal(float deltaTime, WEATHERFADE fade)
{
}

void AWeatherManager::DeinitHeatwave()
{
}

void AWeatherManager::DeinitHeavyRain()
{
    m_fLightningTime = -1.0f;
    m_fThunderTime = -1.0f;
    m_pRain->m_fMagnitude = 0.0f;
}

void AWeatherManager::DeinitLightRain()
{
    m_pRain->m_fMagnitude = 0.0f;
}

void AWeatherManager::DeinitNormal()
{
}

void AWeatherManager::RenderSky()
{
    m_pSky->Render();
}

void __stdcall AWeatherManager::SetScatteringNearFarOffset(float offset)
{
    sm_fScatteringNearFarOffset = offset;
}

float AWeatherManager::GetRainMag()
{
    return m_pRain->m_fMagnitude;
}

void AWeatherManager::OverrideNextWeather(WEATHERTYPE weather)
{
    m_eNextWeather = weather;
}

void AWeatherManager::SetWeatherProbability(WEATHERTYPE weather, WEATHERSEASON season, signed char probability)
{
    sm_aiWeatherProbabilities[weather][season] = probability;
}

void AWeatherManager::SetAestheticsPaused(bool paused)
{
    m_bAestheticsPaused = paused;
}

void AWeatherManager::OnDeactivate()
{
}

void AWeatherManager::OnActivate()
{
}

void AWeatherManager::Test()
{
    m_pSky->ReadValsFromFile();
}

float AWeatherManager::GetWindStrengthAtPosKPH(float x, float y)
{
    return GetWindMagAtPos(x, y) * m_fWindStrength;
}

float AWeatherManager::GetWeatherInterp()
{
    if (m_fCurWeatherTime >= m_fEndOfFade)
        return 1.0f;
    return m_fCurWeatherTime / m_fEndOfFade;
}

float AWeatherManager::GetWindStrengthAsMag()
{
    if (m_fWindStrength > m_fWindSpeed)
        return 1.0f;
    return m_fWindStrength / m_fWindSpeed;
}

AWeatherManager::WEATHERSEASON AWeatherManager::GetCurSeason()
{
    return GetSeason(0.0f);
}

float AWeatherManager::GetWindStrengthInMPH()
{
    return m_fWindStrength * 0.6214f;
}

void AWeatherManager::InitNormal()
{
    m_fEndWaterHeight = 0.0f;
    m_fEndGrassMod = 1.0f;
    g_85005c->SetGlobalButterflyMag(1.0f, m_fEndOfFade);
}

void AWeatherManager::GetLightDirection(WEATHERTYPE weather, Toshi::TVector3& direction)
{
    direction = ASimJPTerrain::s_vSunlight;
}

void AWeatherManager::RenderLightning(Toshi::TPlane& plane)
{
    if (m_fLightningTime <= 0.0f)
        return;
    RenderLightning(plane, m_unk270, m_unk274);
}

void AWeatherManager::DeinitTornado()
{
    AUnit* tornado = AUnit::GetUnitFromProxy(m_oTornado);
    if (tornado)
    {
        AUnitManager::GetUnitManager()->DestroyUnit(tornado);
        m_oTornado = 0;
    }
}
