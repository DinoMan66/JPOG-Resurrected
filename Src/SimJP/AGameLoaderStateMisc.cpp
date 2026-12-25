// AGameLoaderState: removes itself after one update.
#include "AStateClasses.h"
#include "AGameController.h"
#include "ARenderer.h"
#include "TScheduler.h"
#include "TSystem.h"
#include "AParkManager.h"
#include "ATerrainSelection.h"
#include "AApplication.h"
#include "ADummyTask.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

bool AGameLoaderState::OnUpdate(float deltaTime)
{
    bool result = ARootState::OnUpdate(deltaTime);
    RemoveSelf();
    return result;
}

void AGameLoaderState::OnInsertion()
{
    ARootState::OnInsertion();
    Toshi::TScheduler* scheduler = g_oTheApp.GetKernel()->GetScheduler();
    *m_unk48 = static_cast<AGameController*>(scheduler->CreateTask(AGameController::m_sClass, g_oTheApp.GetUpdate1RootTask()));
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    g_oTheApp.GetRootTask()->GetARenderer()->SetLoadingMessage(locale->Get(0x1801));
    AGameController::SetInitialisePark(true);
    (*m_unk48)->Create();
    (*m_unk48)->GetParkManager();
    AParkManager::GetTerrainSelection()->Activate(false);
}
