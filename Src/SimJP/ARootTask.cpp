// ARootTask: owner of the game's systems.
#include "ARootTask.h"
#include "TNewDelete.h"
#include "TKernelInterface.h"
#include "TScheduler.h"
#include "AInputHandler.h"
#include "AVibrationManager.h"
#include "AApplication.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ARootTask)














ARootStateController* ARootTask::GetRootStateController() const
{
    return m_pRootStateController;
}

AInputHandler* ARootTask::GetInputSystem()
{
    return m_pInputSystem;
}

AGUISystem* ARootTask::GetGUISystem()
{
    return m_pGUISystem;
}

ACameraManager* ARootTask::GetCameraManager() const
{
    return m_pCameraManager;
}

AAnimationSystem* ARootTask::GetAnimationSystem()
{
    return m_pAnimationSystem;
}

void __stdcall ARootTask::GetWaterSettings(int& reflection, int& quality)
{
    reflection = ms_iWaterSetting0;
    quality = ms_iWaterSetting1;
}

void __stdcall ARootTask::SetWaterSettings(int reflection, int quality)
{
    ms_iWaterSetting0 = reflection;
    ms_iWaterSetting1 = quality;
}

void __stdcall ARootTask::GetSkySettings(int& setting0, int& setting1, float& setting2)
{
    setting0 = ms_iSkySetting0;
    setting1 = ms_iSkySetting1;
    setting2 = ms_fSkySetting2;
}

void __stdcall ARootTask::SetSkySettings(int setting0, int setting1, float setting2)
{
    ms_iSkySetting0 = setting0;
    ms_iSkySetting1 = setting1;
    ms_fSkySetting2 = setting2;
}

void ARootTask::TestMemoryPoint()
{
}

bool ARootTask::IsLoadedMaterialLibrary(int library)
{
    return m_aMaterialLibraries[library].m_iRefCount > 0;
}

const char* ARootTask::GetMaterialLibraryName(int library)
{
    return ms_apszMaterialLibraryNames[library];
}

const char* ARootTask::GetSkuName()
{
    return "win";
}

AUnitManager* ARootTask::GetUnitManager()
{
    if (m_pGameController != 0)
    {
        return m_pGameController->GetUnitManager();
    }
    return 0;
}

bool ARootTask::OnUpdate(float deltaTime)
{
    return true;
}
