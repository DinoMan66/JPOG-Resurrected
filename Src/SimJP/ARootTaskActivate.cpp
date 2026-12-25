// ARootTask: turning the game's systems on and off.
#include "ARootTask.h"
#include "AAnimationSystem.h"
#include "ACameraManager.h"
#include "AFeatureInfo.h"
#include "AFrontEndController.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "AInputHandler.h"
#include "AMissionController.h"
#include "AMoviePlayer.h"
#include "AOptions.h"
#include "AParticleSystem.h"
#include "ARenderer.h"
#include "ARootStateController.h"
#include "ASaveData.h"
#include "ASoundManager.h"
#include "AVibrationManager.h"

ARootTask::~ARootTask()
{
    delete m_pFeatureInfo;
    delete m_pOptions;
    if (m_pMoviePlayer)
    {
        delete m_pMoviePlayer;
    }
}

void ARootTask::OnActivate()
{
    if (m_pGUISystem)
    {
        m_pGUISystem->Activate(true);
    }
    if (m_pRenderer)
    {
        m_pRenderer->Activate(true);
    }
    if (m_pAnimationSystem)
    {
        m_pAnimationSystem->Activate(true);
    }
    if (m_pInputSystem)
    {
        m_pInputSystem->Activate(true);
    }
    if (m_pRootStateController)
    {
        m_pInputSystem->Activate(true);
    }
    if (m_pMissionController)
    {
        m_pMissionController->Activate(true);
    }
    if (m_pCameraManager)
    {
        m_pCameraManager->Activate(true);
    }
    if (m_pParticleSystem)
    {
        m_pParticleSystem->Activate(true);
    }
    TTask::OnActivate();
}

void ARootTask::OnDeactivate()
{
    if (m_pGUISystem)
    {
        m_pGUISystem->Activate(false);
    }
    if (m_pRenderer)
    {
        m_pRenderer->Activate(false);
    }
    if (m_pAnimationSystem)
    {
        m_pAnimationSystem->Activate(false);
    }
    if (m_pInputSystem)
    {
        m_pInputSystem->Activate(false);
    }
    if (m_pRootStateController)
    {
        m_pInputSystem->Activate(false);
    }
    if (m_pMissionController)
    {
        m_pMissionController->Activate(false);
    }
    if (m_pCameraManager)
    {
        m_pCameraManager->Activate(false);
    }
    if (m_pParticleSystem)
    {
        m_pParticleSystem->Activate(false);
    }
    TTask::OnDeactivate();
}

void ARootTask::OnChildDied(const Toshi::TClass& childClass, const Toshi::TTask* child)
{
    if (child == m_pFrontEndController)
    {
        m_pFrontEndController = 0;
    }
    else if (child == m_pGameController)
    {
        m_pGameController = 0;
    }
    else if (child == m_pAnimationSystem)
    {
        m_pAnimationSystem = 0;
    }
    else if (child == m_pGUISystem)
    {
        m_pGUISystem = 0;
    }
    else if (child == m_pInputSystem)
    {
        m_pInputSystem = 0;
    }
    else if (child == m_pRenderer)
    {
        m_pRenderer = 0;
    }
    else if (child == m_pRootStateController)
    {
        m_pRootStateController = 0;
    }
    else if (child == m_pSoundSystem)
    {
        m_pSoundSystem = 0;
    }
    else if (child == m_pMissionController)
    {
        m_pMissionController = 0;
    }
}

bool ARootTask::IsRenderWorld()
{
    AGameController* controller = m_pGameController;
    return controller && controller->IsCreated() && controller->IsParkVisible() && (!controller->IsDying() ? true : false);
}

void ARootTask::CreateInputSystem()
{
    m_pInputSystem->Create();
    m_pVibrationManager->Create();
    m_pVibrationManager->Activate(false);
}

bool ARootTask::Serialise(ASaveData& data)
{
    data.f47d860(m_pGameController);
    data.f47d7d0(m_pMissionController);
    return true;
}
