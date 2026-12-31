// AWeatherManager (SimJP.exe): weather, wind, rain and seasons of the park.
#ifndef AWEATHERMANAGER_H
#define AWEATHERMANAGER_H
class ASky;
#include "TObject.h"
#include "TTask.h"
#include "TVector.h"
#include "AUnit.h"


using Toshi::TClass;
using Toshi::TObject;

class ASimJPRiverGeneration;

class ARain
{
public:
    ~ARain();
    void f5fcb80(float maxDrops);

    /* 0x00 */ unsigned char m_unk00[8];
    /* 0x08 */ float m_fMagnitude;
    /* 0x0C */ float m_unk0C;
};

extern int g_8c56bc;  // passed on by UpdateHeatWave
extern int g_8c56c0;  // passed on by UpdateHeatWave

namespace Toshi
{
    class TMaterial;
    class TPlane;
    class TSysMesh;
}

class AWeatherManager : public Toshi::TTask
{
    friend class AWeatherForecastPopup;
    TOSHI_DECLARE_CLASS(AWeatherManager)

public:
    void RenderLightning(Toshi::TPlane& plane);
    void RenderLightning(Toshi::TPlane& plane, float unk1, float unk2);

public:
    // Values from DeinitWeather's switch; the names follow the Init/Deinit/Update functions.
    enum WEATHERTYPE
    {
        WEATHER_NORMAL,
        WEATHER_LIGHTRAIN,
        WEATHER_HEAVYRAIN,
        WEATHER_TORNADO,
        WEATHER_HEATWAVE,
        NUM_WEATHERTYPES
    };
    // GetSeason returns 1 for months 5 to 10 (names invented).
    enum WEATHERSEASON
    {
        SEASON_DRY,
        SEASON_WET
    };
    // name: guess (UpdateLightRain raises, lowers or keeps the rain)
    enum WEATHERFADE
    {
        WEATHERFADE_IN,
        WEATHERFADE_OUT,
        WEATHERFADE_NONE
    };
    // Bits of m_uiCheats. name: guess (SetCheat)
    enum WEATHERCHEAT
    {
        WEATHERCHEAT_NORMAL = 1,
        WEATHERCHEAT_RAIN = 2,
        WEATHERCHEAT_HEATWAVE = 4,
        WEATHERCHEAT_NO_TORNADO = 8
    };
    // The light, sky and water of one weather type (0xF0 bytes). name: from LoadWeatherVals
    struct WeatherVals : public Toshi::TNodeList<WeatherVals>::TNode
    {
        ~WeatherVals() {}

        /* 0x0C */ unsigned char m_unk0C[0x50];
        /* 0x5C */ Toshi::TVector3 m_oAmbient;
        /* 0x68 */ unsigned char m_unk68[0x64];
        /* 0xCC */ float m_fWaterSpec;
        /* 0xD0 */ float m_fWaterRough;
        /* 0xD4 */ unsigned char m_unkD4[0x1C];
    };
    // Sent to listeners when the weather type changes.
    class AWeatherChangedEvent
    {
    public:
        /* 0x00 */ WEATHERTYPE m_eWeather;
        /* 0x04 */ float m_fTemperature;
    };

public:
    AWeatherManager();
    virtual ~AWeatherManager();
public:
    const ASky& GetSky();
    void LockCurrentWeatherType(bool lock);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TQuaternion& GetWindObjectFacing()
    {
        return m_oWindObjectFacing;
    }
    float GetWindStrengthInKPH();
    const Toshi::TVector3& GetWindDir();
    // weather types 1 and 2 are rain
    __declspec(dllexport) bool IsRaining()
    {
        if (m_eCurrentWeather == 1 || m_eCurrentWeather == 2)
        {
            return true;
        }
        return false;
    }
    float GetNextNextTemperature();
    float GetNextTemperature();
    int GetNextWeatherMonth();
    int GetCurWeatherMonth();
    int GetNextNextWeatherMonth();
    WEATHERTYPE GetNextNextWeather();
    WEATHERTYPE GetNextWeather();
    WEATHERTYPE GetPreviousWeather();
    __declspec(dllexport) WEATHERTYPE GetCurrentWeather()
    {
        return m_eCurrentWeather;
    }
    __declspec(dllexport) float GetCurrentTemperature()
    {
        return m_fCurrentTemperature;
    }
    float GetVisitorFatigueModifier();
    float GetVisitorThirstModifier();
    int GetVisitorSatOffset();
    float GetHelicopterSpeedModifier();
    float GetCleanerSpeedModifier();
    float GetDinoRageTimeModifier();
    float GetDinoFatigueModifier();
    float GetDinoThirstModifier();
private:
    void IncrementVisitorStats(int count, bool raining);
    void UpdateHeatWave(float deltaTime, WEATHERFADE fade);
    void UpdateTornado(float deltaTime, WEATHERFADE fade);
    void UpdateNormal(float deltaTime, WEATHERFADE fade);
    void DeinitHeatwave();
    void DeinitHeavyRain();
    void DeinitLightRain();
    void DeinitNormal();
    void DeinitTornado();
    void DeinitWeather(WEATHERTYPE weather);
    void ResetModiferVars();
    void SetLightColour(const Toshi::TVector3& ambient, const Toshi::TVector3& diffuse);
public:
    void RenderSky();
    void LoadAmbientAndDiffuse();
    void GetLightDirection(WEATHERTYPE weather, Toshi::TVector3& direction);
private:
    void InitNormal();
    void InitTornado();
public:
    static void __stdcall SetScatteringNearFarOffset(float offset);
    float GetRainMag();
    void SetWeather(WEATHERTYPE weather);
    void OverrideNextWeather(WEATHERTYPE weather);
    void SetWeatherProbability(WEATHERTYPE weather, WEATHERSEASON season, signed char probability);
    void SetAestheticsPaused(bool paused);
    virtual void OnDeactivate();
    virtual void OnActivate();
    void Test();

private:
    int GetMonth(float time);

    void SetBackGroundColour(const Toshi::TVector3& colour);

    /* 0x24 */ Toshi::TEmitter<AWeatherManager, AWeatherChangedEvent> m_oWeatherChangeEmitter;
    /* 0x30 */ float m_fCurWeatherTime;
    /* 0x34 */ float m_fWeatherDuration;
    /* 0x38 */ float m_fEndOfFade;               // name: string "EndOfFade"
    /* 0x3C */ float m_fNextWeatherTime;
    /* 0x40 */ float m_fCurrentTemperature;
    /* 0x44 */ float m_fNextTemperature;
    /* 0x48 */ float m_fNextNextTemperature;
public:
    /* 0x4C */ WEATHERTYPE m_eCurrentWeather;
private:
    /* 0x50 */ WEATHERTYPE m_ePreviousWeather;
    /* 0x54 */ WEATHERTYPE m_eNextWeather;
    /* 0x58 */ WEATHERTYPE m_eNextNextWeather;
    /* 0x5C */ int m_eFadeIn;                    // name: string "CurFadeIn"
    /* 0x60 */ int m_eFadeOut;                   // name: string "CurFadeOut"
    /* 0x64 */ int m_eFadeType;                  // name: string "CurFadeType"
    /* 0x68 */ int m_eOldFadeType;               // name: string "OldFadeType"
    /* 0x6C */ Toshi::TNodeList<WeatherVals> m_aWeatherVals[NUM_WEATHERTYPES];
    /* 0xBC */ WeatherVals m_oDefaultVals;       // for a weather type without its own values
    /* 0x1AC */ WeatherVals* m_unk1AC;
    /* 0x1B0 */ WeatherVals* m_unk1B0;
    /* 0x1B4 */ Toshi::TVector3 m_oStartAmb;     // name: string "StartAmb"
    /* 0x1C0 */ Toshi::TVector3 m_oEndAmb;       // name: string "EndAmb"
    /* 0x1CC */ Toshi::TVector3 m_oStartLight;   // name: string "StartLight"
    /* 0x1D8 */ Toshi::TVector3 m_oEndLight;     // name: string "EndLight"
    /* 0x1E4 */ unsigned char m_unk1E4[4];
    /* 0x1E8 */ float m_fStartWaterHeight;       // name: string "StartWaterHeight"
    /* 0x1EC */ float m_fEndWaterHeight;         // name: string "EndWaterHeight"
    /* 0x1F0 */ float m_fStartWaterSpec;         // name: string "StartWaterSpec"
    /* 0x1F4 */ float m_fEndWaterSpec;           // name: string "EndWaterSpec"
    /* 0x1F8 */ float m_fStartWaterRough;        // name: string "StartWaterRough"
    /* 0x1FC */ float m_fEndWaterRough;          // name: string "EndWaterRough"
    /* 0x200 */ float m_fStartGrassMod;          // name: string "StartGrassMod"
    /* 0x204 */ float m_fEndGrassMod;            // name: string "EndGrassMod"
    /* 0x208 */ Toshi::TVector3 m_oWindDir;
    /* 0x214 */ Toshi::TVector3 m_oNewWindDir;   // name: string "NewWindDir"
    /* 0x220 */ float m_fOldWindDirAngle;        // name: string "OldWindDirAngle"
    /* 0x224 */ float m_fNewWindDirAngle;        // name: string "NewWindDirAngle"
    /* 0x228 */ float m_fCurWindDirAngle;        // name: string "CurWindDirAngle"
    /* 0x22C */ float m_fWindStrength;
    /* 0x230 */ float m_fOldWindStrength;        // name: string "OldWindStrength"
    /* 0x234 */ float m_fNewWindStrength;        // name: string "NewWindStrength"
    /* 0x238 */ float m_fWindSpeed;              // name: string "WindSpeed"
    /* 0x23C */ Toshi::TVector3 m_oNewWindPos;   // name: string "NewWindPos"
    /* 0x248 */ int m_unk248;
    /* 0x24C */ float m_fDinoThirstModifier;
    /* 0x250 */ float m_fDinoFatigueModifier;
    /* 0x254 */ float m_fDinoRageTimeModifier;
    /* 0x258 */ float m_fCleanerSpeedModifier;
    /* 0x25C */ float m_fHelicopterSpeedModifier;
    /* 0x260 */ int m_iVisitorSatOffset;
    /* 0x264 */ float m_fVisitorThirstModifier;
    /* 0x268 */ float m_fVisitorFatigueModifier;
    /* 0x26C */ Toshi::TManagedPtr<AUnitProxy> m_oTornado;   // name: guess, from DeinitTornado
    /* 0x270 */ float m_unk270;
    /* 0x274 */ float m_unk274;
    /* 0x278 */ float m_fTimeToNextThunder;      // name: string "TimeToNextThunder"
    /* 0x27C */ float m_fLightningTime;
    /* 0x280 */ float m_fThunderTime;
    /* 0x284 */ float m_fLightningLength;        // name: string "LightningLength"
    /* 0x288 */ float m_fThunderLength;          // name: string "ThunderLength"
    /* 0x28C */ float m_fTimeToDecTreeDensity;   // name: string "TimeToDecTreeDensity"
    /* 0x290 */ int m_unk290;
    /* 0x294 */ ASimJPRiverGeneration* m_apLightning[3];        // the shape of a lightning flash; name: caller (RenderLightning)
    /* 0x2A0 */ Toshi::TSysMesh* m_unk2A0;
    /* 0x2A4 */ Toshi::TSysMesh* m_unk2A4;
    /* 0x2A8 */ Toshi::TMaterial* m_unk2A8;
    /* 0x2AC */ Toshi::TMaterial* m_unk2AC;
    /* 0x2B0 */ int* m_unk2B0;
    /* 0x2B4 */ ARain* m_pRain;
    /* 0x2B8 */ bool m_bWeatherChanged;  // set by SetWeather (name invented)
    /* 0x2B9 */ unsigned char m_unk2B9[0x3];
    /* 0x2BC */ ASky* m_pSky;
    /* 0x2C0 */ bool m_bIssuedStormWarning;      // name: string "IssuedStormWarning"
    /* 0x2C1 */ unsigned char m_unk2C1[0x3];
    /* 0x2C4 */ Toshi::TQuaternion m_oWindObjectFacing;
public:
    /* 0x2D4 */ bool m_bWeatherLocked;
private:
    /* 0x2D5 */ unsigned char m_unk2D5[0x3];
    /* 0x2D8 */ unsigned int m_uiCheats;
    /* 0x2DC */ bool m_bAestheticsPaused;

    static float sm_fScatteringNearFarOffset;
    static unsigned char sm_aiWeatherProbabilities[NUM_WEATHERTYPES][2];
    static float sm_fLightRainMaxDrops;
    static float sm_fHeavyRainMaxDrops;
    static int sm_iNumMeshNodes;

    // The first values of a weather type, or the default ones. Inline helper: GetLightAmbient* repeat it. name: guess
    WeatherVals* GetWeatherVals(WEATHERTYPE weather)
    {
        if (m_aWeatherVals[weather].Count() > 0)
        {
            return m_aWeatherVals[weather].Head();
        }
        return &m_oDefaultVals;
    }

public:
    __declspec(dllexport) Toshi::TEmitter<AWeatherManager, AWeatherChangedEvent>& GetWeatherChangeEmitter()
    {
        return m_oWeatherChangeEmitter;
    }

public:
    float GetWindMagAtPos(float x, float y);

public:
    float GetWindStrengthAtPosKPH(float x, float y);

public:
    float GetWeatherInterp();

public:
    float GetWindStrengthAsMag();
    float GetWindStrengthInMPH();

private:
    AWeatherManager::WEATHERSEASON GetSeason(float);

private:
    AWeatherManager::WEATHERSEASON GetCurSeason();
public:
    virtual bool Create();

protected:
    virtual bool OnUpdate(float);

public:
    virtual void OnDestroy();

public:
    void UpdateLightning(float);

private:
    void UpdateTreeDensity(float, int, int, bool);

public:
    void CreateLightningAtPos(float, float);
    void CreateThunderFlash();
    static Toshi::TLString __stdcall GetWeatherTypeLabel(WEATHERTYPE weather);
    static Toshi::TLString __stdcall GetWeatherSeasonLabel(WEATHERSEASON season);
    void GetLightAmbient(WEATHERTYPE weather, Toshi::TVector3& ambient);
    void GetLightAmbientStructures(WEATHERTYPE weather, Toshi::TVector3& ambient);
    void GetLightAmbientDinosaurs(WEATHERTYPE weather, Toshi::TVector3& ambient);
    Toshi::TVector3 GetTornadoPos();
    void SetCheat(WEATHERCHEAT cheat);
    static void __stdcall SetAesDetail();

private:
    WEATHERTYPE GetNewWeatherType(WEATHERSEASON season);
    void InitLightRain();
    void InitHeavyRain();
    void InitHeatwave();
    void UpdateLightRain(float deltaTime, WEATHERFADE fade);

public:
    bool Serialise(ASaveData &);

private:
    void UpdateFadeLighting();

public:
    void ReInit();
};

#include "ASky.h"      // needs WEATHERTYPE

#endif
