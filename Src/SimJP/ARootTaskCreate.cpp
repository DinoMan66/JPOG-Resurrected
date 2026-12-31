// ARootTask: creating the game's systems once they have been allocated, and
// releasing the shared material libraries on shutdown.
#include "ARootTask.h"
#include "AParticleSystem.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "ATacMapState.h"
#include "APrim.h"
#include "AOptions.h"
#include "AOptionLogic.h"
#include "AFrontEndSplashState.h"
#include "ABINKMoviePlayer.h"
#include "AConstants.h"
#include "ARenderer.h"
#include "AMissionController.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "AAnimationSystem.h"

// A renderer that fails to create is dropped.
void ARootTask::CreateARenderer()
{
    if (!m_pRenderer || !m_pRenderer->Create())
        m_pRenderer = 0;
}

// A GUI system that fails to create is dropped, like the renderer.
void ARootTask::CreateGUISystem()
{
    if (!m_pGUISystem || !m_pGUISystem->Create())
        m_pGUISystem = 0;
}

void ARootTask::InitialiseConstants()
{
    AConstants::Initialise();
}

void ARootTask::CreateMissionController()
{
    m_pMissionController->Create();
}

void ARootTask::CreateSoundSystem()
{
    m_pSoundSystem->Create();
}

void ARootTask::CreateGameStateController()
{
    m_pRootStateController->Create();
}

void ARootTask::CreateAnimationSystem()
{
    m_pAnimationSystem->Create();
}

void ARootTask::CreateCameraManager()
{
    m_pCameraManager->Create();
}

void ARootTask::OnDestroy()
{
    UnloadMaterialLibrary(7);
    UnloadMaterialLibrary(11);
    UnloadMaterialLibrary(8);
    TTask::OnDestroy();
}

// Opens the display with the options' screen settings (falling back from 32 to 16 bits a pixel) and logs
// the device it found.
bool ARootTask::CreateRenderInterface()
{
    int width = 640;
    int height = 480;
    bool windowed = false;
    bool bestZ = true;
    int depth = 32;
    m_pOptions->GetOption("ScreenWidth", width);
    m_pOptions->GetOption("ScreenHeight", height);
    m_pOptions->GetOption("ScreenDepth", depth);
    m_pOptions->GetOption("ScreenBestZ", bestZ);
    m_pOptions->GetOption("ScreenWindowed", windowed);
    Toshi::TRenderInterface::DisplayParams params(width, height, depth, 0, windowed);
    const Toshi::TRenderAdapter::Mode::Device* device = CreateDisplayDevice(params, bestZ);
    if (!device)
    {
        if (params.uiColourDepth == 32)
        {
            params.uiColourDepth = 16;
            m_pOptions->PutOption("ScreenDepth", 16);
            device = CreateDisplayDevice(params, bestZ);
        }
        if (!device)
        {
            Toshi::TRenderInterface::GetRenderer()->FailedDisplayMessageBox();
            return false;
        }
    }
    if (m_pRenderInterface->CreateDisplay(&params) == true)
    {
        Toshi::TCString().Format("--------------\n").Print();
        Toshi::TCString().Format("Found Device [%s]:\n", device->GetTypeString()).Print();
        Toshi::TCString().Format("  Width=%d\n", device->GetMode()->GetWidth()).Print();
        Toshi::TCString().Format("  Height=%d\n", device->GetMode()->GetHeight()).Print();
        Toshi::TCString().Format("  ColourDepth=Supports[%s], Using [%d]\n", device->GetMode()->Is32Bit() ? "32" : "16", params.uiColourDepth).Print();
        Toshi::TCString().Format("  SupportsHardwareTnL=%s\n", device->SupportsHardwareTransfomations() ? "Yes" : "No").Print();
        Toshi::TCString().Format("  SupportsWindowed=%s, Using %s\n", device->CanRenderWindowed() ? "Yes" : "No",
            params.bWindowed == true ? "Windowed" : "Fullscreen").Print();
        Toshi::TCString().Format("--------------\n").Print();
    }
    m_pRenderInterface->CreateMaterialLibraryManager();
    m_pRenderer->DeserialiseOptions(*m_pOptions);
    return true;
}

const Toshi::TRenderAdapter::Mode::Device* ARootTask::CreateDisplayDevice(Toshi::TRenderInterface::DisplayParams& params, bool stencil)
{
    const Toshi::TRenderAdapter::Mode::Device* device;
    if (stencil == true)
    {
        params.eDepthStencilFormat = 4;
        device = m_pRenderInterface->FindDevice(&params);
        if (!device)
        {
            params.eDepthStencilFormat = 2;
            device = m_pRenderInterface->FindDevice(&params);
            if (!device)
            {
                params.eDepthStencilFormat = 3;
                device = m_pRenderInterface->FindDevice(&params);
                if (!device)
                {
                    params.eDepthStencilFormat = 0;
                    device = m_pRenderInterface->FindDevice(&params);
                    if (!device)
                    {
                        params.eDepthStencilFormat = 1;
                        device = m_pRenderInterface->FindDevice(&params);
                    }
                }
            }
        }
    }
    else
    {
        device = m_pRenderInterface->FindDevice(&params);
        if (device)
        {
            params.eDepthStencilFormat = 0;
        }
        else
        {
            params.eDepthStencilFormat = 1;
            device = m_pRenderInterface->FindDevice(&params);
            if (!device)
            {
                params.eDepthStencilFormat = 2;
                device = m_pRenderInterface->FindDevice(&params);
                if (!device)
                {
                    params.eDepthStencilFormat = 4;
                    device = m_pRenderInterface->FindDevice(&params);
                    if (!device)
                    {
                        params.eDepthStencilFormat = 3;
                        device = m_pRenderInterface->FindDevice(&params);
                    }
                }
            }
        }
    }
    return device;
}
