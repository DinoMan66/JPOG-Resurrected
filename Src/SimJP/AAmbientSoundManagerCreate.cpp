// AAmbientSoundManager::Create: the sounds of the terrains in every weather, and the size of the grid.
#include "AAmbientSoundManager.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

bool AAmbientSoundManager::Create()
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load("Data/AmbSound.ini", properties) == false)
    {
        return false;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    const PPropertyValue* value = properties.GetProperty(pool->Get("AmbientSounds"));
    if (!value)
    {
        return false;
    }
    PProperties* sounds = value->GetProperties();
    value = sounds->GetProperty(pool->Get("Normal"));
    if (value)
    {
        LoadWeatherSubGroup(m_aWeatherSounds[SOUNDWEATHER_NORMAL], value->GetProperties());
    }
    value = sounds->GetProperty(pool->Get("LightRain"));
    if (value)
    {
        LoadWeatherSubGroup(m_aWeatherSounds[SOUNDWEATHER_LIGHT_RAIN], value->GetProperties());
    }
    value = sounds->GetProperty(pool->Get("HeavyRain"));
    if (value)
    {
        LoadWeatherSubGroup(m_aWeatherSounds[SOUNDWEATHER_HEAVY_RAIN], value->GetProperties());
    }
    value = sounds->GetProperty(pool->Get("Tornado"));
    if (value)
    {
        LoadWeatherSubGroup(m_aWeatherSounds[SOUNDWEATHER_TORNADO], value->GetProperties());
    }
    value = sounds->GetProperty(pool->Get("Heatwave"));
    if (value)
    {
        LoadWeatherSubGroup(m_aWeatherSounds[SOUNDWEATHER_HEATWAVE], value->GetProperties());
    }

    // Two squares are taken off, but not from the smallest grid
    int gridWidth = 3;
    int gridHeight = 3;
    value = sounds->GetProperty(pool->Get("GridWidth"));
    if (value)
    {
        gridWidth = value->GetInteger();
    }
    value = sounds->GetProperty(pool->Get("GridHeight"));
    if (value)
    {
        gridHeight = value->GetInteger();
    }
    if (gridWidth > 3)
    {
        gridWidth -= 2;
    }
    if (gridHeight > 3)
    {
        gridHeight -= 2;
    }
    CreateSoundIDGrid(gridWidth, gridHeight);

    m_fOceanMinPercentWater = 0.7f;
    m_fSwampMinPercentWater = 0.4f;
    m_fSwampTreeMinPercentTree = 0.4f;
    m_fLandTreeMinPercentTree = 0.4f;
    m_fHighMinPercentHigh = 0.3f;
    value = sounds->GetProperty(pool->Get("OceanMinPercentWater"));
    if (value)
    {
        m_fOceanMinPercentWater = value->GetFloat();
    }
    value = sounds->GetProperty(pool->Get("SwampMinPercentWater"));
    if (value)
    {
        m_fSwampMinPercentWater = value->GetFloat();
    }
    value = sounds->GetProperty(pool->Get("SwampTreeMinPercentTree"));
    if (value)
    {
        m_fSwampTreeMinPercentTree = value->GetFloat();
    }
    value = sounds->GetProperty(pool->Get("LandTreeMinPercentTree"));
    if (value)
    {
        m_fLandTreeMinPercentTree = value->GetFloat();
    }
    value = sounds->GetProperty(pool->Get("HighMinPercentHigh"));
    if (value)
    {
        m_fHighMinPercentHigh = value->GetFloat();
    }
    m_fHighSoundHeight = 20.0f;
    value = sounds->GetProperty(pool->Get("HighSoundHeight"));
    if (value)
    {
        m_fHighSoundHeight = value->GetFloat();
    }
    return true;
}
