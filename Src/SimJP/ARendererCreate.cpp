// ARenderer: the scenes and viewports of the game and of the sky.
#include "ARenderer.h"
#include "ACamera.h"
#include "AOptions.h"
#include "TCameraObject.h"
#include "TRenderInterface.h"
#include "TScene.h"
#include "TViewport.h"

bool ARenderer::OnCreate()
{
    Toshi::TRenderInterface* renderer = Toshi::TRenderInterface::GetRenderer();
    const Toshi::TRenderInterface::DisplayParams* params = renderer->GetCurrentDisplayParams();
    renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8));
    m_oOptionLoadListener.Connect(AOptions::GetOptions()->GetOptionLoadEmitter(), this, OnOptionLoad, 0);
    renderer->SetLightDirectionMatrix(ms_mLightDir);
    renderer->SetLightColourMatrix(ms_mLightCol);

    Toshi::TScene* scene = static_cast<Toshi::TScene*>(renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(0x11)));
    scene->SetName("MainScene");
    m_pViewport = scene->CreateViewport("MainViewport", 0, true);
    m_pViewport->SetX(0.0f);
    m_pViewport->SetY(0.0f);
    m_pViewport->SetWidth(static_cast<float>(params->iWidth));
    m_pViewport->SetHeight(static_cast<float>(params->iHeight));
    m_pViewport->SetMinZ(0.0f);
    m_pViewport->SetMaxZ(1.0f);
    m_pViewport->AllowBackgroundClear(false);
    m_pViewport->AllowDepthClear(false);
    Toshi::TCameraObject* camera = scene->GetDefaultCamera(static_cast<Toshi::TScene::DEFCAMERA>(4));
    camera->SetViewport(m_pViewport);
    camera->SetFOV(ACamera::DEFAULT_FIELDOFVIEW);

    m_pSkyScene = static_cast<Toshi::TScene*>(renderer->CreateResource(&Toshi::TScene::m_sClass, "SkyScene", 0));
    m_pSkyScene->Create();
    m_pSkyViewport = m_pSkyScene->CreateViewport("SkyViewport", 0, true);
    m_pSkyViewport->SetX(0.0f);
    m_pSkyViewport->SetY(0.0f);
    m_pSkyViewport->SetWidth(static_cast<float>(params->iWidth));
    m_pSkyViewport->SetHeight(static_cast<float>(params->iHeight));
    m_pSkyViewport->SetMinZ(0.0f);
    m_pSkyViewport->SetMaxZ(1.0f);
    m_pSkyViewport->AllowBackgroundClear(true);
    m_pSkyViewport->AllowDepthClear(true);
    m_pSkyViewport->SetBackgroundColour(0, 0, 0, 255);
    Toshi::TCameraObject* skyCamera = m_pSkyScene->GetDefaultCamera(static_cast<Toshi::TScene::DEFCAMERA>(4));
    skyCamera->SetViewport(m_pSkyViewport);
    skyCamera->SetFOV(ACamera::DEFAULT_FIELDOFVIEW);

    m_oRenderListener.Connect(&m_pViewport->GetRenderEmitter(), this, RenderHandler, -1);
    m_oRenderSkyListener.Connect(&m_pSkyViewport->GetRenderEmitter(), this, RenderSkyHandler, 0);
    return Toshi::TTask::OnCreate();
}
