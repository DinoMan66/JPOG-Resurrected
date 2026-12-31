// AAmbientSoundManager (SimJP.exe): the manager of the park background sounds.
#ifndef AAMBIENTSOUNDMANAGER_H
#define AAMBIENTSOUNDMANAGER_H
#include "TObject.h"
#include "TPString.h"

using Toshi::TClass;
using Toshi::TObject;

class PProperties;

class AAmbientSoundManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAmbientSoundManager)

public:
    enum ESOUNDWEATHER
    {
        SOUNDWEATHER_NORMAL,        // names: caller (Update2DSound)
        SOUNDWEATHER_LIGHT_RAIN,
        SOUNDWEATHER_HEAVY_RAIN,
        SOUNDWEATHER_TORNADO,
        SOUNDWEATHER_HEATWAVE,
        NUM_SOUNDWEATHERS
    };

    AAmbientSoundManager();
    virtual ~AAmbientSoundManager();

private:
    void UpdateTornadoSound(float deltaTime);
    void UpdateHeatwaveSound(float deltaTime);

private:
    void TurnOffAllSounds();

public:
    bool Create();
    bool Destroy();

private:
    // The sounds of one kind of terrain
    class ASoundSetting
    {
    public:
        ASoundSetting();
        ~ASoundSetting();
        void SetNumSounds(int count);                                                   // names: caller (LoadTerrainSubGroup)
        void SetSound(int index, const Toshi::TPCString& name, float chance);

        struct ASoundChance                                                             // name: caller
        {
            /* 0x00 */ int m_iSample;
            /* 0x04 */ float m_fChance;
        };

        /* 0x00 */ ASoundChance* m_pSounds;     // name: guess (the destructor frees it)
        /* 0x04 */ int m_iNumSounds;
    };

    struct AWeatherSounds
    {
        ASoundSetting m_aTerrainSettings[6];
    };

    bool LoadTerrainSubGroup(ASoundSetting& setting, PProperties* properties);
    bool LoadWeatherSubGroup(AWeatherSounds& sounds, PProperties* properties);

    /* 0x04 */ AWeatherSounds m_aWeatherSounds[5];
    // One entry per square of the sound grid
    /* 0xF4 */ int* m_piSoundIDs;                       // names of the grid members: caller (CreateSoundIDGrid)
    /* 0xF8 */ unsigned char* m_unkF8;
    /* 0xFC */ int* m_unkFC;
    /* 0x100 */ int* m_unk100;
    /* 0x104 */ int* m_unk104;
    /* 0x108 */ int m_iGridWidth;
    /* 0x10C */ int m_iGridHeight;
    /* 0x110 */ bool m_bPaused;
    /* 0x111 */ unsigned char m_unk111[3];
    /* 0x114 */ ESOUNDWEATHER m_eWeather;               // names: caller (SetNewWeather)
    /* 0x118 */ ESOUNDWEATHER m_ePreviousWeather;
    /* 0x11C */ float m_unk11C;
    /* 0x120 */ float m_unk120;
    /* 0x124 */ int m_iBlendState;
    // names: string (Create reads them under these names from the sound file)
    /* 0x128 */ float m_fHighSoundHeight;
    /* 0x12C */ float m_fOceanMinPercentWater;
    /* 0x130 */ float m_fSwampMinPercentWater;
    /* 0x134 */ float m_fSwampTreeMinPercentTree;
    /* 0x138 */ float m_fLandTreeMinPercentTree;
    /* 0x13C */ float m_fHighMinPercentHigh;
    // The sounds that have no position; names: caller (Init2DSounds)
    /* 0x140 */ int m_iLightRainSound;
    /* 0x144 */ int m_iHeavyRainSound;
    /* 0x148 */ int m_iNormalSound;
    /* 0x14C */ int m_iLightRainWindSound;
    /* 0x150 */ int m_iHeavyRainWindSound;
    /* 0x154 */ int m_iHeavyRainWindSound2;
    /* 0x158 */ int m_iNormalSound2;

public:
    void SetNewWeather(ESOUNDWEATHER, float);
    void PauseAll();
    void UnPauseAll();

private:
    void CreateSoundIDGrid(int, int);
    void SetAllVolume(float);
    void SetAllBlendingVolume(float);
    void TurnOffAllBlendingSounds();
    void Init2DSounds(ESOUNDWEATHER);
    void Update2DSound(ESOUNDWEATHER, float);
    void TurnOff2DSounds(ESOUNDWEATHER);
    void UpdateNormalSound(float);
    void UpdateLightRainSound(float);
    void UpdateHeavyRainSound(float);
};

#endif
