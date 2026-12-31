// AWeatherManager: the weather types.
#include "AWeatherManager.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AEnvironmentManager.h"
#include "AMusicManager.h"
#include "AOptions.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "AParticles.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "AUnit.h"
#include "TSystem.h"
#include "TTerrainShader.h"

extern AApplication g_oTheApp;

extern float g_840c80;  // the ambient light of the structures
extern float g_840c84;  // the ambient light of the dinosaurs
extern float g_8c51c0;  // the time between two flashes of thunder; the original gives the first one a negative time
extern int g_8c56b8;    // how long heavy rain takes to change the density of the trees
extern int g_8c56b4;    // how long light rain takes to change the density of the trees
Toshi::TLString AWeatherManager::GetWeatherTypeLabel(WEATHERTYPE weather)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    switch (weather)
    {
    case WEATHER_NORMAL:
        return locale->Get(0x2054);
    case WEATHER_LIGHTRAIN:
        return locale->Get(0x2055);
    case WEATHER_HEAVYRAIN:
        return locale->Get(0x2056);
    case WEATHER_TORNADO:
        return locale->Get(0x2057);
    case WEATHER_HEATWAVE:
        return locale->Get(0x2058);
    }
    return Toshi::TLString();
}

Toshi::TLString AWeatherManager::GetWeatherSeasonLabel(WEATHERSEASON season)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    switch (season)
    {
    case SEASON_DRY:
        return locale->Get(0x2059);
    case SEASON_WET:
        return locale->Get(0x205A);
    }
    return Toshi::TLString();
}

void AWeatherManager::GetLightAmbient(WEATHERTYPE weather, Toshi::TVector3& ambient)
{
    ambient = GetWeatherVals(weather)->m_oAmbient;
}

void AWeatherManager::GetLightAmbientStructures(WEATHERTYPE weather, Toshi::TVector3& ambient)
{
    ambient = GetWeatherVals(weather)->m_oAmbient;
    ambient.Multiply(g_840c80);
}

void AWeatherManager::GetLightAmbientDinosaurs(WEATHERTYPE weather, Toshi::TVector3& ambient)
{
    ambient = GetWeatherVals(weather)->m_oAmbient;
    ambient.Multiply(g_840c84);
}

Toshi::TVector3 AWeatherManager::GetTornadoPos()
{
    if (!m_oTornado || !m_oTornado->m_pUnit)
    {
        return Toshi::TVector3::VEC_ZERO;
    }
    return m_oTornado->m_pUnit->GetSteer().GetPosition();
}

float AWeatherManager::GetWindMagAtPos(float x, float z)
{
    float windX = x * 2.0f + m_oNewWindPos.x;
    float windZ = z * 2.0f + m_oNewWindPos.z;
    return AParkManager::GetTerrain()->GetNoiseTexture().GetCurSectionTextureValue(windX, windZ);
}

void AWeatherManager::CreateLightningAtPos(float x, float z)
{
    ASoundManager* sounds = ASoundManager::GetInstance();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    Toshi::TVector3 position = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->GetPosition();
    int channel = sounds->PlaySound3D(746, position, 1, 1.0f);
    sounds->SetPitch(channel, random.GetFloat2() * 0.15f + 1.0f);
    sounds->SetPaused(channel, false);
    m_fLightningTime = m_fLightningLength;
    m_unk270 = x;
    m_unk274 = z;
}

void AWeatherManager::CreateThunderFlash()
{
    ASoundManager* sounds = ASoundManager::GetInstance();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    Toshi::TVector3 position = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->GetPosition();
    int channel = sounds->PlaySound3D(746, position, 1, 1.0f);
    sounds->SetPitch(channel, random.GetFloat2() * 0.15f + 1.0f);
    sounds->SetPaused(channel, false);
    m_fThunderTime = m_fThunderLength;
}

void AWeatherManager::SetCheat(WEATHERCHEAT cheat)
{
    if (cheat == WEATHERCHEAT_NORMAL || cheat == WEATHERCHEAT_RAIN || cheat == WEATHERCHEAT_HEATWAVE)
    {
        m_uiCheats = (m_uiCheats & ~7) | cheat;
        WEATHERTYPE weather = WEATHER_NORMAL;
        switch (cheat)
        {
        case WEATHERCHEAT_NORMAL:
            weather = WEATHER_NORMAL;
            m_eNextNextWeather = WEATHER_NORMAL;
            break;
        case WEATHERCHEAT_RAIN:
            weather = WEATHER_LIGHTRAIN;
            if (m_eNextNextWeather != WEATHER_LIGHTRAIN && m_eNextNextWeather != WEATHER_HEAVYRAIN)
            {
                m_eNextNextWeather = (g_oTheApp.GetRootTask()->GetRandom().GetInt(2) & 1) ? WEATHER_LIGHTRAIN : WEATHER_HEAVYRAIN;
            }
            break;
        case WEATHERCHEAT_HEATWAVE:
            weather = WEATHER_HEATWAVE;
            m_eNextNextWeather = WEATHER_HEATWAVE;
            break;
        }
        SetWeather(weather);
    }
    else
    {
        m_uiCheats |= cheat;
        if (cheat == WEATHERCHEAT_NO_TORNADO && m_eCurrentWeather == WEATHER_TORNADO)
        {
            SetWeather(WEATHER_NORMAL);
        }
    }
}

void AWeatherManager::SetAesDetail()
{
    int detail = 2;
    g_oTheApp.GetRootTask()->GetOptions()->GetOption("Effects", detail);
    switch (detail)
    {
    case 0:
        sm_fLightRainMaxDrops = 8.0f;
        sm_fHeavyRainMaxDrops = 18.0f;
        sm_iNumMeshNodes = 36;
        break;
    case 1:
        sm_fLightRainMaxDrops = 14.0f;
        sm_fHeavyRainMaxDrops = 31.0f;
        sm_iNumMeshNodes = 63;
        break;
    default:
        sm_fLightRainMaxDrops = 20.0f;
        sm_fHeavyRainMaxDrops = 45.0f;
        sm_iNumMeshNodes = 90;
        break;
    }
}

int AWeatherManager::GetMonth(float time)
{
    int month = 0;
    unsigned int year = 0;
    AParkManager::GetParkTime()->ConvertTimeToDate(AParkManager::GetParkTime()->GetTotalParkTime() + time - m_fCurWeatherTime, month, year);
    return month;
}

AWeatherManager::WEATHERTYPE AWeatherManager::GetNewWeatherType(WEATHERSEASON season)
{
    unsigned int value = g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 100);
    for (int i = 0; i < NUM_WEATHERTYPES; i++)
    {
        if (value < sm_aiWeatherProbabilities[i][season])
        {
            return static_cast<WEATHERTYPE>(i);
        }
        value -= sm_aiWeatherProbabilities[i][season];
    }
    return WEATHER_NORMAL;
}

void AWeatherManager::InitLightRain()
{
    m_fEndWaterHeight = 0.0f;
    m_fEndGrassMod = 1.0f;
    AParkManager::GetEnvironmentManager()->SetGlobalButterflyMag(0.0f, m_fEndOfFade);
    m_fDinoRageTimeModifier = 0.5f;
    m_fCleanerSpeedModifier = 0.85f;
    m_pRain->f5fcb80(sm_fLightRainMaxDrops);
    m_pRain->m_unk0C = 60.0f;
    AParkManager::GetTerrain()->GetTerrainShader()->vf19(0.15f);
    AParkManager::GetTerrain()->GetTerrainShader()->vf23(0.02f, 0.09f);
    ALensFlareGroupParticles* flares = AParkManager::GetGroupFlares();
    flares->m_unk54 = 1.0f / m_fEndOfFade;
    flares->m_unk4C = 0;
    m_fTimeToDecTreeDensity = m_fNextWeatherTime / static_cast<float>(g_8c56b4);
    m_unk290 = 0;
}

void AWeatherManager::InitHeavyRain()
{
    m_fEndWaterHeight = 0.0f;
    m_fEndGrassMod = 1.0f;
    AParkManager::GetEnvironmentManager()->SetGlobalButterflyMag(0.0f, m_fEndOfFade);
    m_fDinoRageTimeModifier = 2.0f;
    m_fCleanerSpeedModifier = 0.85f;
    m_fHelicopterSpeedModifier = 0.5f;
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    m_pRain->f5fcb80(sm_fHeavyRainMaxDrops);
    m_pRain->m_unk0C = 80.0f;
    AParkManager::GetTerrain()->GetTerrainShader()->vf19(0.3f);
    AParkManager::GetTerrain()->GetTerrainShader()->vf23(0.07f, 0.15f);
    m_fTimeToNextThunder = random.GetFloat() * -g_8c51c0 - 2.0f * g_8c51c0;
    AMusicManager* music = AMusicManager::GetInstance();
    if (random.GetInt(2) & 1)
    {
        music->PlayTrack(static_cast<AMusic::MUSICID>(0x12), 0);
    }
    else
    {
        music->PlayTrack(static_cast<AMusic::MUSICID>(0x14), 0);
    }
    ASoundManager::GetInstance()->PlaySound(0x21B);
    ALensFlareGroupParticles* flares = AParkManager::GetGroupFlares();
    flares->m_unk54 = 1.0f / m_fEndOfFade;
    flares->m_unk4C = 0;
    m_fTimeToDecTreeDensity = m_fNextWeatherTime / static_cast<float>(g_8c56b8);
    m_unk290 = 0;
}

void AWeatherManager::InitHeatwave()
{
    m_fVisitorThirstModifier = 10.0f;
    m_fVisitorFatigueModifier = 10.0f;
    m_fDinoThirstModifier = 2.0f;
    m_fDinoFatigueModifier = 2.0f;
    AParkManager::GetEnvironmentManager()->SetGlobalButterflyMag(1.0f, m_fEndOfFade);
    m_fEndWaterHeight = 0.6f;
    m_fEndGrassMod = 0.5f;
    m_fTimeToDecTreeDensity = m_fNextWeatherTime / static_cast<float>(g_8c56bc);
    m_unk290 = 0;
}

void AWeatherManager::UpdateLightRain(float deltaTime, WEATHERFADE fade)
{
    switch (fade)
    {
    case WEATHERFADE_IN:
        m_pRain->m_fMagnitude = m_fCurWeatherTime / m_fEndOfFade;
        break;
    case WEATHERFADE_OUT:
        m_pRain->m_fMagnitude = 1.0f - m_fCurWeatherTime / m_fEndOfFade;
        break;
    case WEATHERFADE_NONE:
        m_pRain->m_fMagnitude = 1.0f;
        break;
    }
    UpdateTreeDensity(deltaTime, g_8c56b4, g_8c56c0, false);
}
