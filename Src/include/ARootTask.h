// ARootTask (SimJP.exe): owner of the game's systems.
#ifndef AROOTTASK_H
#define AROOTTASK_H
#include "TObject.h"
#include "TTask.h"
#include "AGameController.h"
#include "TPString.h"
#include "TRandom.h"
#include "TManagedPtr.h"
#include "TRenderInterface.h"

using Toshi::TClass;
using Toshi::TObject;

class AAnimationSystem;
class ACameraManager;
class AFeatureInfo;
class AFrontEndController;
class AGUISystem;
class ASaveData;
class AInputHandler;
class AVibrationManager;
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
class TLString;

}


// One entry per material library name (ARootTask::FindMaterialLibrary searches 26 names).
struct AMaterialLibraryRef
{
    /* 0x00 */ unsigned int m_uiLibrary;  // handle given back to TMaterialLibraryManager::UnloadMaterialLibrary (name invented)
    /* 0x04 */ int m_iRefCount;
};

class ARootTask : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ARootTask)

public:
    enum
    {
        NUM_MATERIAL_LIBRARIES = 26,        // FindMaterialLibrary's loop bound and "not found" result
        FIRST_DINOSAUR_LIBRARY = 16,        // UnloadDinosaurLibraries' range (names invented)
        LAST_DINOSAUR_LIBRARY = 24
    };

    ARootTask();
    virtual ~ARootTask();
public:
    __declspec(dllexport) static void __stdcall ShowLoadTip(bool show)
    {
        ms_bShowLoadTip = show;
    }
    __declspec(dllexport) static float __stdcall GetFarClip()
    {
        return ms_fFarClip;
    }
    __declspec(dllexport) static void __stdcall SetFarClip(float farClip)
    {
        ms_fFarClip = farClip;
    }
    __declspec(dllexport) Toshi::AMoviePlayer* GetMoviePlayer()
    {
        return m_pMoviePlayer;
    }
    __declspec(dllexport) bool IsDeserialising()
    {
        return m_bDeserialising;
    }
    __declspec(dllexport) void SetCheatMode(bool cheatMode)
    {
        m_bCheatMode = cheatMode;
    }
    __declspec(dllexport) bool IsCheatMode() const
    {
        return m_bCheatMode;
    }
    __declspec(dllexport) AFeatureInfo* GetFeatureInfo()
    {
        return m_pFeatureInfo;
    }
    __declspec(dllexport) AParticleSystem* GetParticleSystem() const
    {
        return m_pParticleSystem;
    }
    __declspec(dllexport) ASoundManager* GetSoundSystem() { return m_pSoundSystem; }
    __declspec(dllexport) AMissionController* GetMissionController()
    {
        return m_pMissionController;
    }
    __declspec(dllexport) ARenderer* GetARenderer()
    {
        return m_pRenderer;
    }
    __declspec(dllexport) AFrontEndController* GetFrontEndController() const
    {
        return m_pFrontEndController;
    }
    // In-class inline: the original never calls it out of line (AMission::RemoveAllMailMessages reads the pointer directly).
    __declspec(dllexport) AGameController* GetGameController()
    {
        return m_pGameController;
    }
    __declspec(dllexport) AOptions* GetOptions()
    {
        return m_pOptions;
    }
    ARootStateController* GetRootStateController() const;
    AInputHandler* GetInputSystem();
    AGUISystem* GetGUISystem();
    ACameraManager* GetCameraManager() const;
    AAnimationSystem* GetAnimationSystem();
    __declspec(dllexport) Toshi::TRandom& GetRandom()
    {
        return m_oRandom;
    }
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
    void UnloadMaterialLibrary(int library);
    void UnloadFrontEndController();
    void UnloadGameController();
    void LoadFrontEndController();
    int FindMaterialLibrary(const char* name);
    void UnloadDinosaurLibraries();
    void IncrementLoadingProgress(float amount, const char* text, int textID);      // parameter names: guess

protected:
    virtual void OnDestroy();

private:
    bool CreateRenderInterface();
    void CreateARenderer();
    void InitialiseConstants();
    void CreateMissionController();
    void CreateSoundSystem();
    void CreateGameStateController();
    void CreateCameraManager();
    void CreateAnimationSystem();
    void CreateGUISystem();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TManagedPtr<Toshi::TRenderInterface> GetRenderInterface()
    {
        return m_pRenderInterface;
    }

private:
    /* 0x24 */ AOptions* m_pOptions;
    /* 0x28 */ AFrontEndController* m_pFrontEndController;
    /* 0x2C */ AGameController* m_pGameController;
    /* 0x30 */ AAnimationSystem* m_pAnimationSystem;
    /* 0x34 */ AGUISystem* m_pGUISystem;
    /* 0x38 */ AInputHandler* m_pInputSystem;
    /* 0x3C */ Toshi::TRandom m_oRandom;
    /* 0xD0 */ Toshi::TManagedPtr<Toshi::TRenderInterface> m_pRenderInterface;
    /* 0xD4 */ ARenderer* m_pRenderer;
    /* 0xD8 */ ARootStateController* m_pRootStateController;
    /* 0xDC */ ASoundManager* m_pSoundSystem;
    /* 0xE0 */ AMissionController* m_pMissionController;
    /* 0xE4 */ AFeatureInfo* m_pFeatureInfo;
    /* 0xE8 */ AVibrationManager* m_pVibrationManager;
    /* 0xEC */ ACameraManager* m_pCameraManager;
    /* 0xF0 */ Toshi::AMoviePlayer* m_pMoviePlayer;
    /* 0xF4 */ AParticleSystem* m_pParticleSystem;
    /* 0xF8 */ AMaterialLibraryRef m_aMaterialLibraries[NUM_MATERIAL_LIBRARIES];
    /* 0x1C8 */ bool m_bCheatMode;
    /* 0x1C9 */ bool m_bDeserialising;
    /* 0x1CC */ float m_unk1CC;
    /* 0x1D0 */ float m_unk1D0;

    static bool ms_bShowLoadTip;
    static float ms_fFarClip;
    static int ms_iWaterSetting0;
    static int ms_iWaterSetting1;
    static int ms_iSkySetting0;
    static int ms_iSkySetting1;
    static float ms_fSkySetting2;
    static const char* sm_aszMaterialLibraryNames[];
public:
    virtual bool OnCreate();

public:
    virtual void OnChildDied(Toshi::TClass const &, Toshi::TTask const *);

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    void AllocateAnimationSystem();
    void AllocateGameStateController();
    void AllocateSoundSystem();
    void AllocateMissionController();

public:
    Toshi::TPCString GetSkuString();

public:
    void LoadMaterialLibrary(int);

private:
    void AllocateCameraManager();
    void AllocateARenderer();

public:
    void EndLoadingProgress();

public:
    bool IsRenderWorld();
    bool Serialise(ASaveData &);
    bool Deserialise(ASaveData& data);

private:
    void CreateInputSystem();

public:
    void SetStatusMessage(char const *);
    void SetStatusMessage(Toshi::TCString const &);
    void SetStatusMessage(Toshi::TLString const &);

private:
    void AllocateRenderInterface();
    void AllocateGUISystem();
    void FinishFrontEndLoading();

private:
    void AllocateInputSystem();

public:
    void LoadGameController();
    void StartLoadingProgress();

private:
    void InitTerrain();

public:
    static void __stdcall SerialiseOptions();
    static void __stdcall DeserialiseOptions();

public:
    static void __stdcall ResetOptions();

private:
    const Toshi::TRenderAdapter::Mode::Device* CreateDisplayDevice(Toshi::TRenderInterface::DisplayParams&, bool);
};

#endif
