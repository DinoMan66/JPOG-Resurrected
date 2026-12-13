// ARootTask (SimJP.exe): owner of the game's systems.
#ifndef AROOTTASK_H
#define AROOTTASK_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AAnimationSystem;
class ACameraManager;
class AFeatureInfo;
class AFrontEndController;
class AGUISystem;
class AInputHandler;
class AMissionController;
class AOptions;
class AParticleSystem;
class ARenderer;
class ARootStateController;
class ASoundManager;
class AUnitManager;

namespace Toshi
{
class AMoviePlayer;

class TRandom
{
public:
    __declspec(dllimport) float GetFloat2();
    unsigned char m_unk00[4];
};
}

class AGameController
{
public:
    /* 0x00 */ unsigned char m_unk00[0x24];
    /* 0x24 */ AUnitManager* m_pUnitManager;
};

struct AMaterialLibraryRef
{
    /* 0x00 */ int m_iRefCount;
    /* 0x04 */ int m_iUnk04;
};

class ARootTask : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARootTask)

public:
    ARootTask();
public:
    static void __stdcall ShowLoadTip(bool show);
    static float __stdcall GetFarClip();
    static void __stdcall SetFarClip(float farClip);
    Toshi::AMoviePlayer* GetMoviePlayer();
    bool IsDeserialising();
    void SetCheatMode(bool cheatMode);
    bool IsCheatMode() const;
    AFeatureInfo* GetFeatureInfo();
    AParticleSystem* GetParticleSystem() const;
    __declspec(dllexport) ASoundManager* GetSoundSystem() { return m_pSoundSystem; }
    AMissionController* GetMissionController();
    ARenderer* GetARenderer();
    AFrontEndController* GetFrontEndController() const;
    AGameController* GetGameController();
    AOptions* GetOptions();
    ARootStateController* GetRootStateController() const;
    AInputHandler* GetInputSystem();
    AGUISystem* GetGUISystem();
    ACameraManager* GetCameraManager() const;
    AAnimationSystem* GetAnimationSystem();
    Toshi::TRandom& GetRandom();
    static void __stdcall GetWaterSettings(int& reflection, int& quality);
    static void __stdcall SetWaterSettings(int reflection, int quality);
    static void __stdcall GetSkySettings(int& setting0, int& setting1, float& setting2);
    static void __stdcall SetSkySettings(int setting0, int setting1, float setting2);
    void TestMemoryPoint();
    bool IsLoadedMaterialLibrary(int library);
    const char* GetMaterialLibraryName(int library);
    const char* GetSkuName();
    AUnitManager* GetUnitManager();
    virtual bool OnUpdate(float deltaTime);

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ AOptions* m_pOptions;
    /* 0x28 */ AFrontEndController* m_pFrontEndController;
    /* 0x2C */ AGameController* m_pGameController;
    /* 0x30 */ AAnimationSystem* m_pAnimationSystem;
    /* 0x34 */ AGUISystem* m_pGUISystem;
    /* 0x38 */ AInputHandler* m_pInputSystem;
    /* 0x3C */ Toshi::TRandom m_oRandom;
    /* 0x40 */ unsigned char m_unk40[0x94];
    /* 0xD4 */ ARenderer* m_pRenderer;
    /* 0xD8 */ ARootStateController* m_pRootStateController;
    /* 0xDC */ ASoundManager* m_pSoundSystem;
    /* 0xE0 */ AMissionController* m_pMissionController;
    /* 0xE4 */ AFeatureInfo* m_pFeatureInfo;
    /* 0xE8 */ unsigned char m_unkE8[0x4];
    /* 0xEC */ ACameraManager* m_pCameraManager;
    /* 0xF0 */ Toshi::AMoviePlayer* m_pMoviePlayer;
    /* 0xF4 */ AParticleSystem* m_pParticleSystem;
    /* 0xF8 */ unsigned char m_unkF8[0x4];
    /* 0xFC */ AMaterialLibraryRef m_aMaterialLibraries[16];
    /* 0x17C */ unsigned char m_unk17C[0x4C];
    /* 0x1C8 */ bool m_bCheatMode;
    /* 0x1C9 */ bool m_bDeserialising;

    static bool ms_bShowLoadTip;
    static float ms_fFarClip;
    static int ms_iWaterSetting0;
    static int ms_iWaterSetting1;
    static int ms_iSkySetting0;
    static int ms_iSkySetting1;
    static float ms_fSkySetting2;
    static const char* ms_apszMaterialLibraryNames[];
};

#endif
