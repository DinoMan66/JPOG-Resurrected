// AWeatherManager: weather, wind, rain and seasons of the park.
#include "AWeatherManager.h"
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

const Toshi::TQuaternion& AWeatherManager::GetWindObjectFacing()
{
    return m_oWindObjectFacing;
}

float AWeatherManager::GetWindStrengthInKPH()
{
    return m_fWindStrength;
}

const Toshi::TVector3& AWeatherManager::GetWindDir()
{
    return m_oWindDir;
}

bool AWeatherManager::IsRaining()
{
    if (m_eCurrentWeather == 1 || m_eCurrentWeather == 2)
    {
        return true;
    }
    return false;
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

AWeatherManager::WEATHERTYPE AWeatherManager::GetCurrentWeather()
{
    return m_eCurrentWeather;
}

float AWeatherManager::GetCurrentTemperature()
{
    return m_fCurrentTemperature;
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
    f5fb3e0(deltaTime, g_8c56bc, g_8c56c0, 1);
}

void AWeatherManager::UpdateTornado(float deltaTime, WEATHERFADE fade)
{
    f5f4da0(deltaTime);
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
    m_pSky->f51f5b0();
}

void __stdcall AWeatherManager::SetScatteringNearFarOffset(float offset)
{
    ms_fScatteringNearFarOffset = offset;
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
    ms_aacWeatherProbability[weather][season] = probability;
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
    m_pSky->f51fea0();
}

Toshi::TEmitter<AWeatherManager, AWeatherManager::AWeatherChangedEvent>& AWeatherManager::GetWeatherChangeEmitter()
{
    return m_oWeatherChangeEmitter;
}

float AWeatherManager::GetWindStrengthAtPosKPH(float x, float y)
{
    return GetWindMagAtPos(x, y) * m_fWindStrength;
}

float AWeatherManager::GetWeatherInterp()
{
    if (m_fCurWeatherTime >= m_unk38)
        return 1.0f;
    return m_fCurWeatherTime / m_unk38;
}

float AWeatherManager::GetWindStrengthAsMag()
{
    if (m_fWindStrength > m_unk238)
        return 1.0f;
    return m_fWindStrength / m_unk238;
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
    m_unk1EC = 0.0f;
    m_unk204 = 1.0f;
    g_85005c->SetGlobalButterflyMag(1.0f, m_unk38);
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
