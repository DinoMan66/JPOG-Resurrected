// AWeatherManager (SimJP.exe): weather, wind, rain and seasons of the park.
#ifndef AWEATHERMANAGER_H
#define AWEATHERMANAGER_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class ASky
{
public:
    void f51f5b0();
    void f51fea0();
};

class ARain
{
public:
    /* 0x00 */ unsigned char m_unk00[8];
    /* 0x08 */ float m_fMagnitude;
};

extern int g_8c56bc;  // passed on by UpdateHeatWave
extern int g_8c56c0;  // passed on by UpdateHeatWave

namespace Toshi
{
    class TPlane;
}

class AWeatherManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AWeatherManager)

public:
    void RenderLightning(Toshi::TPlane& plane);
    void RenderLightning(Toshi::TPlane& plane, float unk1, float unk2);

public:
    class AWeatherChangedEvent { };
    enum WEATHERTYPE { };
    enum WEATHERSEASON { };
    enum WEATHERFADE { };

public:
    AWeatherManager();
public:
    const ASky& GetSky();
    void LockCurrentWeatherType(bool lock);
    const Toshi::TQuaternion& GetWindObjectFacing();
    float GetWindStrengthInKPH();
    const Toshi::TVector3& GetWindDir();
    bool IsRaining();
    float GetNextNextTemperature();
    float GetNextTemperature();
    int GetNextWeatherMonth();
    int GetCurWeatherMonth();
    int GetNextNextWeatherMonth();
    WEATHERTYPE GetNextNextWeather();
    WEATHERTYPE GetNextWeather();
    WEATHERTYPE GetPreviousWeather();
    WEATHERTYPE GetCurrentWeather();
    float GetCurrentTemperature();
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
public:
    void RenderSky();
    void GetLightDirection(WEATHERTYPE weather, Toshi::TVector3& direction);
private:
    void InitNormal();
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
    void f5fb3e0(float deltaTime, int unk1, int unk2, bool unk3);
    void f5f4da0(float deltaTime);

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ Toshi::TEmitter<AWeatherManager, AWeatherChangedEvent> m_oWeatherChangeEmitter;
    /* 0x30 */ float m_fCurWeatherTime;
    /* 0x34 */ float m_fWeatherDuration;
    /* 0x38 */ float m_unk38;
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
    /* 0x5C */ unsigned char m_unk5C[0x190];
    /* 0x1EC */ float m_unk1EC;
    /* 0x1F0 */ unsigned char m_unk1F0[0x14];
    /* 0x204 */ float m_unk204;
    /* 0x208 */ Toshi::TVector3 m_oWindDir;
    /* 0x214 */ unsigned char m_unk214[0x18];
    /* 0x22C */ float m_fWindStrength;
    /* 0x230 */ unsigned char m_unk230[0x8];
    /* 0x238 */ float m_unk238;
    /* 0x23C */ unsigned char m_unk23C[0x10];
    /* 0x24C */ float m_fDinoThirstModifier;
    /* 0x250 */ float m_fDinoFatigueModifier;
    /* 0x254 */ float m_fDinoRageTimeModifier;
    /* 0x258 */ float m_fCleanerSpeedModifier;
    /* 0x25C */ float m_fHelicopterSpeedModifier;
    /* 0x260 */ int m_iVisitorSatOffset;
    /* 0x264 */ float m_fVisitorThirstModifier;
    /* 0x268 */ float m_fVisitorFatigueModifier;
    /* 0x26C */ unsigned char m_unk26C[0x4];
    /* 0x270 */ float m_unk270;
    /* 0x274 */ float m_unk274;
    /* 0x278 */ unsigned char m_unk278[0x4];
    /* 0x27C */ float m_fLightningTime;
    /* 0x280 */ float m_fThunderTime;
    /* 0x284 */ unsigned char m_unk284[0x30];
    /* 0x2B4 */ ARain* m_pRain;
    /* 0x2B8 */ unsigned char m_unk2B8[0x4];
    /* 0x2BC */ ASky* m_pSky;
    /* 0x2C0 */ unsigned char m_unk2C0[0x4];
    /* 0x2C4 */ Toshi::TQuaternion m_oWindObjectFacing;
public:
    /* 0x2D4 */ bool m_bWeatherLocked;
private:
    /* 0x2D5 */ unsigned char m_unk2D5[0x7];
    /* 0x2DC */ bool m_bAestheticsPaused;

    static float ms_fScatteringNearFarOffset;
    static signed char ms_aacWeatherProbability[][2];

public:
    Toshi::TEmitter<AWeatherManager, AWeatherChangedEvent>& GetWeatherChangeEmitter();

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
};

#endif
