// ARootTask: loading the front end and showing the progress.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ARootTask.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ADummyTask.h"
#include "AFrontEndController.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "PGUIRenderer.h"
#include "TKernelInterface.h"
#include "TLString.h"
#include "TRenderInterface.h"
#include "TScheduler.h"
#include "TSystem.h"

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
