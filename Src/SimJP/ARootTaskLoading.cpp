// ARootTask: loading the front end and showing the progress.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "ARootTask.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ADummyTask.h"
#include "AFrontEndController.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "AMissionController.h"
#include "ARenderer.h"
#include "ARootStateController.h"
#include "ASaveData.h"
#include "ASoundManager.h"
#include "PGUIRenderer.h"
#include "TGUIInterface.h"
#include "TGUIWidget.h"
#include "TKernelInterface.h"
#include "TLString.h"
#include "TRenderInterface.h"
#include "TScheduler.h"
#include "TSystem.h"
#include "ACameraManager.h"
#include "AWorldCamera.h"
#include "AInputHandler.h"
#include "AParkManager.h"
#include "AParticleSystem.h"
#include "ATerrainSelection.h"
#include "TInputInterface.h"
#include "TNodeTree.h"
#include "TVector.h"

extern AApplication g_oTheApp;

extern bool* g_83d688;

void ARootTask::SetStatusMessage(const char* message)
{
    Toshi::TLString text = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(message));
    m_pRootStateController->GetCurrentHUDState().SetStatusMessage(text);
}

void ARootTask::SetStatusMessage(const Toshi::TCString& message)
{
    Toshi::TLString text = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(message));
    m_pRootStateController->GetCurrentHUDState().SetStatusMessage(text);
}

void ARootTask::SetStatusMessage(const Toshi::TLString& message)
{
    m_pRootStateController->GetCurrentHUDState().SetStatusMessage(message);
}

void ARootTask::LoadFrontEndController()
{
    m_pFrontEndController = static_cast<AFrontEndController*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AFrontEndController::m_sClass, this));
    m_pFrontEndController->Create();
    LoadMaterialLibrary(1);
    LoadMaterialLibrary(25);
    g_oTheApp.GetKernel()->GetSystemTimer()->Reset();
}

void ARootTask::UnloadMaterialLibrary(int library)
{
    Toshi::TMaterialLibraryManager* manager = Toshi::TRenderInterface::GetRenderer()->GetMaterialLibraryManager();
    if (m_aMaterialLibraries[library].m_iRefCount > 0 && --m_aMaterialLibraries[library].m_iRefCount == 0)
    {
        if (m_pAnimationSystem)
        {
            m_pAnimationSystem->UnLoadKeyFrameLibrary(library);
        }
        if (g_83d688[library] == true)
        {
            manager->UnloadMaterialLibrary(m_aMaterialLibraries[library].m_uiLibrary);
            m_aMaterialLibraries[library].m_uiLibrary = 0xFFFFFFFF;
            if (library >= 0 && library <= 6)
            {
                m_pGUISystem->GetTextureFactory()->ResolveMaterials();
            }
        }
    }
}

void ARootTask::AllocateRenderInterface()
{
    g_oTheApp.GetKernel()->LoadInterface("TRenderD3DInterface");
    m_pRenderInterface = static_cast<Toshi::TRenderInterface*>(Toshi::TClass::Find("TRenderD3DInterface", 0)->CreateObject());
    m_pRenderInterface->Create(g_oTheApp.GetKernel());
    m_pRenderInterface->DumpStats();
}

void ARootTask::AllocateGUISystem()
{
    m_pGUISystem = static_cast<AGUISystem*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AGUISystem::m_sClass, g_oTheApp.GetUpdate3RootTask()));
}

void ARootTask::FinishFrontEndLoading()
{
    EndLoadingProgress();
    m_pRootStateController->GetCurrentHUDState().ClearBackgroundPicture();
    AGameController::SetInitialisePark(true);
    m_pGameController->SetParkVisible(true);
    AGUISystem* system = AGUISystem::GetGUISystem();
    system->SetHUDVisible(true);
    system->UpdateHintMessage();
    system->UpdateHUDComponents();
    system->UpdateContextButtonLabels();
    system->RefreshHints();
}

// Reads a saved game while the dialog of the loading is shown. The times are measured, but not used
bool ARootTask::Deserialise(ASaveData& data)
{
    ASoundManager::Pause(true);
    m_bDeserialising = true;
    unsigned short version = data.GetClassVersionMajor(GetClass());
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TGUIWidget* dialog = guiSystem->GetGUIInterface()->FindTopLevelInstance(pool->Get("LoadStatusDialog"), 0);
    dialog->SetState(4u, 4u);
    Toshi::TGUIWidget* message = dialog->FindNamedChild(pool->Get("Message"));
    message->SetState(4u, 0u);
    guiSystem->SetHUDVisible(false);
    m_pRenderer->OnUpdate(1.0f / 30.0f);
    m_pRenderer->OnUpdate(1.0f / 30.0f);
    Toshi::THPTimer timer;
    timer.Update();
    timer.GetCurrent();
    data.f47d740(m_pGameController);
    timer.Update();
    timer.GetCurrent();
    if (version > 1)
    {
        timer.Update();
        timer.GetCurrent();
        data.f47d6b0(m_pMissionController);
        timer.Update();
        timer.GetCurrent();
    }
    m_bDeserialising = false;
    if (AMissionController::GetInstance()->GetMissionIndex() == 0 || !AMissionController::GetInstance()->HasResumed())
    {
        FinishFrontEndLoading();
    }
    ASoundManager::UnPause(true);
    return true;
}

// Loads the park behind the loading screen. The background of the screen depends on what is played: the park itself,
// an exercise or a mission.
void ARootTask::LoadGameController()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TSystem::GetCStringPool();
    // The time is measured, but not used
    Toshi::THPTimer timer;
    timer.Update();
    timer.GetCurrent();
    ASoundManager::Pause(true);
    if (AMissionController::GetInstance()->IsMissionRunning() == true)
    {
        if (AMissionController::GetInstance()->IsMissionAction(-1) == true)
        {
            m_pRootStateController->GetCurrentHUDState().SetBackgroundMatLib("Data/Matlibs/bkg_LoadMiss.tml");
        }
        else
        {
            m_pRootStateController->GetCurrentHUDState().SetBackgroundMatLib("Data/Matlibs/bkg_LoadEx.tml");
        }
    }
    else
    {
        m_pRootStateController->GetCurrentHUDState().SetBackgroundMatLib("Data/Matlibs/bkg_LoadNorm.tml");
    }
    guiSystem->SetHUDVisible(false);
    guiSystem->OnUpdate(1.0f / 30.0f);
    m_pRenderer->OnUpdate(1.0f / 30.0f);
    StartLoadingProgress();
    Toshi::TScheduler* scheduler = g_oTheApp.GetKernel()->GetScheduler();
    m_pRenderer->SetFarClip(GetFarClip());
    LoadMaterialLibrary(9);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.5f, 0, -1);
    LoadMaterialLibrary(11);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.5f, 0, -1);
    LoadMaterialLibrary(13);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.5f, 0, -1);
    LoadMaterialLibrary(12);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.5f, 0, -1);
    LoadMaterialLibrary(11);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.5f, 0, -1);
    LoadMaterialLibrary(2);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.25f, 0, -1);
    LoadMaterialLibrary(10);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(0.25f, 0, -1);
    GetScheduler()->DestroyDyingTasks(this);
    m_pGameController = static_cast<AGameController*>(scheduler->CreateTask(AGameController::m_sClass, this));
    m_pGameController->Create();
    m_pGameController->GetParkManager()->GetTerrainSelection()->Activate(false);
    if (!AMissionController::GetInstance()->IsMissionRunning())
    {
        m_pCameraManager->SetCameraType("AWorldCamera");
        AWorldCamera* camera = static_cast<AWorldCamera*>(m_pCameraManager->GetActiveCamera());
        Toshi::TVector3 focalPoint(500.0f, 0.0f, 500.0f);
        camera->StopAllInterpolations();
        camera->SetFocalPoint(focalPoint, false);
        camera->SetDistance(camera->ConstMaxDistance(), false);
        camera->SetRotation(0.0f, false, false);
        camera->SetInterpFovDirect(false);
    }
    timer.Update();
    timer.GetCurrent();
    InitTerrain();
    ASoundManager::UnPause(true);
    g_oTheApp.GetKernel()->GetSystemTimer()->Reset();
    m_pInputSystem->f667e60()->FlushAll();
    if (AGameController::IsInitialisePark() || AMissionController::GetInstance()->IsMissionRunning())
    {
        FinishFrontEndLoading();
    }
    // The particles are updated after the park
    m_pParticleSystem->m_pTree->Reparent(this, m_pParticleSystem);
    m_pParticleSystem->InitModelParents();
}
