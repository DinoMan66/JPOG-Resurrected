// ARootTask: the game's systems are tasks below the root task.
#include "ARootTask.h"
#include "AApplication.h"
#include "AMissionController.h"
#include "ARootStateController.h"
#include "ASoundManager.h"
#include "AToshiAnimationSystem.h"
#include "TKernelInterface.h"
#include "TScheduler.h"

void ARootTask::AllocateAnimationSystem()
{
    m_pAnimationSystem = static_cast<AToshiAnimationSystem*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(AToshiAnimationSystem::m_sClass, this));
}

void ARootTask::AllocateGameStateController()
{
    m_pRootStateController = static_cast<ARootStateController*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(ARootStateController::m_sClass, this));
}

void ARootTask::AllocateSoundSystem()
{
    m_pSoundSystem = static_cast<ASoundManager*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(ASoundManager::m_sClass, this));
}

void ARootTask::AllocateMissionController()
{
    m_pMissionController = static_cast<AMissionController*>(g_oApplication.GetKernel()->GetScheduler()->CreateTask(AMissionController::m_sClass, this));
}

Toshi::TPCString ARootTask::GetSkuString()
{
    return Toshi::TSystem::GetCStringPool()->Get("win");
}
