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
