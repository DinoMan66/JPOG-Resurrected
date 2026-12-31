// ARootTask: its constructor makes the systems of the game.
#include "AApplication.h"
#include "AFeatureInfo.h"
#include "AOptions.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"
#include "TScheduler.h"

ARootTask::ARootTask()
    : m_pOptions(0), m_pFrontEndController(0), m_pGameController(0), m_pAnimationSystem(0), m_pGUISystem(0), m_pInputSystem(0),
      m_pRenderInterface(0), m_pRenderer(0), m_pRootStateController(0), m_pSoundSystem(0), m_pMissionController(0), m_pFeatureInfo(0),
      m_pCameraManager(0), m_pMoviePlayer(0), m_pParticleSystem(0), m_bCheatMode(false), m_bDeserialising(false), m_unk1CC(0.0f), m_unk1D0(0.0f)
{
    for (int i = 0; i < NUM_MATERIAL_LIBRARIES; i++)
    {
        m_aMaterialLibraries[i].m_uiLibrary = 0xFFFFFFFF;
        m_aMaterialLibraries[i].m_iRefCount = 0;
    }
    m_pFeatureInfo = new AFeatureInfo;
    m_pOptions = new AOptions;
    AllocateRenderInterface();
    AllocateCameraManager();
    AllocateGUISystem();
    AllocateARenderer();
    AllocateAnimationSystem();
    AllocateInputSystem();
    AllocateGameStateController();
    AllocateMissionController();
    AllocateSoundSystem();
    m_pParticleSystem = static_cast<AParticleSystem*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(AParticleSystem::m_sClass, this));
    Toshi::TKernelInterface* kernel = g_oApplication.GetKernel();
    m_pMoviePlayer = 0;
    kernel->LoadInterface("Units");
}
