// ARootTask: the front end controller's lifetime and the shared material libraries.
#include "ARootTask.h"
#include "TScheduler.h"
#include "TRenderInterface.h"
#include "TKernelInterface.h"
#include "AWallManager.h"
#include "AVibrationManager.h"
#include "AUnitManager.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "ARenderer.h"
#include "AParticleSystem.h"
#include "AParkManager.h"
#include "AMissionController.h"
#include "AGameController.h"
#include "AFeatureInfo.h"
#include "ACameraManager.h"
#include "AApplication.h"
#include "AAnimationSystem.h"
#include "AFrontEndController.h"
#include "AGUISystem.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

void ARootTask::UnloadFrontEndController()
{
    if (m_pFrontEndController)
        m_pFrontEndController->DestroyTask();

    AGUISystem::GetGUISystem()->FlushDialogCaches();
    UnloadMaterialLibrary(1);
    UnloadMaterialLibrary(25);
}

// Returns the library's index, or NUM_MATERIAL_LIBRARIES when no library has that name.
int ARootTask::FindMaterialLibrary(const char* name)
{
    for (int library = 0; library < NUM_MATERIAL_LIBRARIES; library++)
    {
        if (Toshi::TSystem::StringCompare(name, ms_apszMaterialLibraryNames[library], -1) == 0)
            return library;
    }
    return NUM_MATERIAL_LIBRARIES;
}

void ARootTask::UnloadDinosaurLibraries()
{
    for (int library = FIRST_DINOSAUR_LIBRARY; library <= LAST_DINOSAUR_LIBRARY; library++)
    {
        if (m_aMaterialLibraries[library].m_iRefCount > 0)
            UnloadMaterialLibrary(library);
    }
}

void ARootTask::UnloadGameController()
{
    if (m_pGameController == 0)
    {
        return;
    }
    AGUISystem::GetGUISystem()->FlushDialogCaches();
    m_pFeatureInfo->ClearAll();
    AVibrationManager::ms_pVibrationManager->RemoveAllVibrations();
    AParkManager::GetWallManager()->DestroyAllUnits();
    AUnitManager::GetUnitManager()->DestroyAllUnits();
    m_pCameraManager->SetDefaultCamera();
    m_pGameController->DestroyTask();
    g_oTheApp.GetKernel()->GetScheduler()->DestroyDyingTasks(m_pGameController);
    m_pGameController = 0;
    m_pRenderer->LeaveInGameState();
    m_pParticleSystem->StopAllParticles();
    m_pParticleSystem->DestroyModels();
    m_pAnimationSystem->DestroyAllModels();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    UnloadMaterialLibrary(9);
    UnloadMaterialLibrary(11);
    UnloadMaterialLibrary(13);
    UnloadMaterialLibrary(12);
    UnloadMaterialLibrary(11);
    UnloadMaterialLibrary(2);
    UnloadMaterialLibrary(10);
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    UnloadDinosaurLibraries();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    g_oTheApp.GetRootTask()->GetFeatureInfo()->ClearAll();
    AMissionController::GetInstance()->Flush();
    m_pRootStateController->GetCurrentHUDState().ClearBackgroundPicture();
    ASoundManager* soundManager = ASoundManager::GetInstance();
    soundManager->ResetPause();
    soundManager->UnLoadInGameSections();
}
