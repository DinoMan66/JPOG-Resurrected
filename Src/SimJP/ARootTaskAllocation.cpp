// ARootTask: the tasks that live under the update and render tasks.
#include "ARootTask.h"
#include "TTask.h"
#include "AVibrationManager.h"
#include "AInputHandler.h"
#include "AApplication.h"
#include "ADummyTask.h"
#include "ACameraManager.h"
#include "ARenderer.h"
#include "TKernelInterface.h"
#include "TScheduler.h"

void ARootTask::AllocateCameraManager()
{
    ADummyTask* parent = g_oApplication.GetUpdate3RootTask();
    m_pCameraManager = static_cast<ACameraManager*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(ACameraManager::m_sClass, parent));
}

void ARootTask::AllocateARenderer()
{
    ADummyTask* parent = g_oApplication.GetRenderRootTask();
    m_pRenderer = static_cast<ARenderer*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(ARenderer::m_sClass, parent));
}

void ARootTask::AllocateInputSystem()
{
    Toshi::TScheduler* scheduler = g_oApplication.GetKernel()->GetScheduler();
    Toshi::TTask* parent = g_oApplication.GetInputRootTask();
    m_pInputSystem = static_cast<AInputHandler*>(scheduler->CreateTask(AInputHandler::m_sClass, parent));
    m_pVibrationManager = static_cast<AVibrationManager*>(scheduler->CreateTask(AVibrationManager::m_sClass, parent));
}
