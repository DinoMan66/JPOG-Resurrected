// AAmbientSoundManager: the grid of positional sounds and the sounds without a position.
#include "AAmbientSoundManager.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AWeatherManager.h"
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

AAmbientSoundManager::AAmbientSoundManager()
{
    m_piSoundIDs = 0;
    m_unkFC = 0;
    m_unk100 = 0;
    m_unkF8 = 0;
    m_unk104 = 0;
    m_iGridWidth = 0;
    m_iGridHeight = 0;
    m_iBlendState = 2;
    m_eWeather = NUM_SOUNDWEATHERS;
    m_ePreviousWeather = NUM_SOUNDWEATHERS;
    m_bPaused = false;
    m_iLightRainSound = -1;
    m_iHeavyRainSound = -1;
    m_iLightRainWindSound = -1;
    m_iHeavyRainWindSound = -1;
    m_iHeavyRainWindSound2 = -1;
    m_iNormalSound = -1;
    m_iNormalSound2 = -1;
}

AAmbientSoundManager::~AAmbientSoundManager()
{
    delete[] m_piSoundIDs;
    delete[] m_unk104;
    delete[] m_unkFC;
    delete[] m_unk100;
    delete[] m_unkF8;
}

void AAmbientSoundManager::SetNewWeather(ESOUNDWEATHER weather, float blendTime)
{
    if (m_eWeather == weather)
    {
        return;
    }
    m_ePreviousWeather = m_eWeather;
    m_unk11C = m_unk120 = 0.5f * blendTime;
    m_eWeather = weather;
    m_iBlendState = 1;
}

void AAmbientSoundManager::PauseAll()
{
    if (m_bPaused == true)
    {
        return;
    }
    m_bPaused = true;
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        soundManager->SetPaused(m_piSoundIDs[i], true);
    }
    soundManager->SetPaused(m_iLightRainSound, true);
    soundManager->SetPaused(m_iHeavyRainSound, true);
    soundManager->SetPaused(m_iNormalSound, true);
    soundManager->SetPaused(m_iLightRainWindSound, true);
    soundManager->SetPaused(m_iHeavyRainWindSound, true);
    soundManager->SetPaused(m_iHeavyRainWindSound2, true);
    soundManager->SetPaused(m_iNormalSound2, true);
}

void AAmbientSoundManager::UnPauseAll()
{
    if (!m_bPaused)
    {
        return;
    }
    m_bPaused = false;
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        soundManager->SetPaused(m_piSoundIDs[i], false);
    }
    soundManager->SetPaused(m_iLightRainSound, false);
    soundManager->SetPaused(m_iHeavyRainSound, false);
    soundManager->SetPaused(m_iNormalSound, false);
    soundManager->SetPaused(m_iLightRainWindSound, false);
    soundManager->SetPaused(m_iHeavyRainWindSound, false);
    soundManager->SetPaused(m_iHeavyRainWindSound2, false);
    soundManager->SetPaused(m_iNormalSound2, false);
}

void AAmbientSoundManager::CreateSoundIDGrid(int width, int height)
{
    m_iGridWidth = width;
    m_iGridHeight = height;
    m_piSoundIDs = new int[m_iGridWidth * m_iGridHeight];
    m_unkF8 = new unsigned char[m_iGridWidth * m_iGridHeight];
    m_unkFC = new int[m_iGridWidth * m_iGridHeight];
    m_unk100 = new int[m_iGridWidth * m_iGridHeight];
    m_unk104 = new int[m_iGridWidth * m_iGridHeight];
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        m_piSoundIDs[i] = -1;
        m_unkFC[i] = -1;
        m_unk100[i] = -1;
        m_unkF8[i] = 0;
        m_unk104[i] = 6;
    }
}

void AAmbientSoundManager::SetAllVolume(float volume)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        soundManager->SetVolume(m_piSoundIDs[i], volume);
    }
}

void AAmbientSoundManager::SetAllBlendingVolume(float volume)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        if (m_unk104[i] != 0)
        {
            soundManager->SetVolume(m_piSoundIDs[i], volume);
        }
    }
}

void AAmbientSoundManager::TurnOffAllSounds()
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        soundManager->StopSound(m_piSoundIDs[i]);
        m_piSoundIDs[i] = -1;
    }
}

void AAmbientSoundManager::TurnOffAllBlendingSounds()
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (int i = 0; i < m_iGridWidth * m_iGridHeight; i++)
    {
        if (m_unk104[i] != 0)
        {
            soundManager->StopSound(m_piSoundIDs[i]);
            m_piSoundIDs[i] = -1;
        }
    }
}

void AAmbientSoundManager::Init2DSounds(ESOUNDWEATHER weather)
{
    ASoundManager* soundManager = ASoundManager::GetInstance();
    g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->GetPosition();
    if (weather == SOUNDWEATHER_NORMAL)
    {
        m_iNormalSound = soundManager->PlaySound(0x2F4, 1, 0.0f);
        soundManager->SetPaused(m_iNormalSound, false);
        m_iNormalSound2 = soundManager->PlaySound(0x2F5, 1, 0.0f);
        soundManager->SetPaused(m_iNormalSound2, false);
    }
    else if (weather == SOUNDWEATHER_LIGHT_RAIN)
    {
        m_iLightRainSound = soundManager->PlaySound(0x2E1, 1, 0.0f);
        soundManager->SetPaused(m_iLightRainSound, false);
        m_iLightRainWindSound = soundManager->PlaySound(0x2E2, 1, 0.0f);
        soundManager->SetPaused(m_iLightRainWindSound, false);
    }
    else if (weather == SOUNDWEATHER_HEAVY_RAIN)
    {
        m_iHeavyRainSound = soundManager->PlaySound(0x2F7, 1, 0.0f);
        soundManager->SetPaused(m_iHeavyRainSound, false);
        m_iHeavyRainWindSound = soundManager->PlaySound(0x2E2, 1, 0.0f);
        m_iHeavyRainWindSound2 = soundManager->PlaySound(0x2F6, 1, 0.0f);
        soundManager->SetPaused(m_iHeavyRainWindSound, false);
        soundManager->SetPaused(m_iHeavyRainWindSound2, false);
    }
}

void AAmbientSoundManager::Update2DSound(ESOUNDWEATHER weather, float volume)
{
    if (m_bPaused == true)
    {
        return;
    }
    switch (weather)
    {
    case SOUNDWEATHER_NORMAL:
        UpdateNormalSound(volume);
        break;
    case SOUNDWEATHER_LIGHT_RAIN:
        UpdateLightRainSound(volume);
        break;
    case SOUNDWEATHER_HEAVY_RAIN:
        UpdateHeavyRainSound(volume);
        break;
    case SOUNDWEATHER_TORNADO:
        UpdateTornadoSound(volume);
        break;
    case SOUNDWEATHER_HEATWAVE:
        UpdateHeatwaveSound(volume);
        break;
    }
}

void AAmbientSoundManager::TurnOff2DSounds(ESOUNDWEATHER weather)
{
    ASoundManager* soundManager = ASoundManager::GetInstance();
    if (weather == SOUNDWEATHER_NORMAL)
    {
        soundManager->StopSound(m_iNormalSound);
        m_iNormalSound = -1;
        soundManager->StopSound(m_iNormalSound2);
        m_iNormalSound2 = -1;
    }
    else if (weather == SOUNDWEATHER_LIGHT_RAIN)
    {
        soundManager->StopSound(m_iLightRainSound);
        m_iLightRainSound = -1;
        soundManager->StopSound(m_iLightRainWindSound);
        m_iLightRainWindSound = -1;
    }
    else if (weather == SOUNDWEATHER_HEAVY_RAIN)
    {
        soundManager->StopSound(m_iHeavyRainSound);
        m_iHeavyRainSound = -1;
        soundManager->StopSound(m_iHeavyRainWindSound);
        soundManager->StopSound(m_iHeavyRainWindSound2);
        m_iHeavyRainWindSound = -1;
        m_iHeavyRainWindSound2 = -1;
    }
}

void AAmbientSoundManager::UpdateNormalSound(float volume)
{
    if (volume != 1.0f)
    {
        g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->GetPosition();
        ASoundManager* soundManager = ASoundManager::GetInstance();
        soundManager->SetVolume(m_iNormalSound, volume);
        soundManager->SetVolume(m_iNormalSound2, volume);
    }
}

void AAmbientSoundManager::UpdateLightRainSound(float volume)
{
    ASoundManager* soundManager = ASoundManager::GetInstance();
    g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->GetPosition();
    float wind = AParkManager::GetWeatherManager()->GetWindMagAtPos(500.0f, 500.0f);
    soundManager->SetPitch(m_iLightRainSound, wind * 0.4f + 0.6f);
    float rainVolume = wind * 0.55f + 0.45f;
    float windVolume = wind * 0.7f + 0.2f;
    soundManager->SetVolume(m_iLightRainSound, volume * rainVolume);
    soundManager->SetVolume(m_iLightRainWindSound, volume * windVolume);
}

// The sounds of one kind of weather, a group for each kind of terrain
bool AAmbientSoundManager::LoadWeatherSubGroup(AWeatherSounds& sounds, PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    const PPropertyValue* value = properties->GetProperty(pool->Get("Ocean"));
    if (value)
    {
        LoadTerrainSubGroup(sounds.m_aTerrainSettings[0], value->GetProperties());
    }
    value = properties->GetProperty(pool->Get("SwampTree"));
    if (value)
    {
        LoadTerrainSubGroup(sounds.m_aTerrainSettings[1], value->GetProperties());
    }
    value = properties->GetProperty(pool->Get("SwampBarren"));
    if (value)
    {
        LoadTerrainSubGroup(sounds.m_aTerrainSettings[2], value->GetProperties());
    }
    value = properties->GetProperty(pool->Get("LandTree"));
    if (value)
    {
        LoadTerrainSubGroup(sounds.m_aTerrainSettings[3], value->GetProperties());
    }
    value = properties->GetProperty(pool->Get("LandBarren"));
    if (value)
    {
        LoadTerrainSubGroup(sounds.m_aTerrainSettings[4], value->GetProperties());
    }
    value = properties->GetProperty(pool->Get("HighLand"));
    if (value)
    {
        LoadTerrainSubGroup(sounds.m_aTerrainSettings[5], value->GetProperties());
    }
    return true;
}
