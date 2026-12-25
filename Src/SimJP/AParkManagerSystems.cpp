// AParkManager: starting, pausing and resetting the systems of the park.
#include "AWeatherManager.h"
#include "AParkManager.h"
#include "AApplication.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AAwardItem.h"
#include "AFossilHuntManager.h"
#include "AGameController.h"
#include "AMissionController.h"
#include "AParkEventSystem.h"
#include "AParticleSystem.h"
#include "ARegisteredClasses.h"
#include "AResearchManager.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASteerManager.h"
#include "ATreeManager.h"
#include "AUnitManager.h"
#include "AUnitSelection.h"
#include "TScheduler.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

void AParkManager::OnActivate()
{
    m_pParkEventSystem->Activate(true);
    m_pResearchManager->Activate(true);
    m_pAwardManager->Activate(true);
    m_pFossilHuntManager->Activate(true);
    m_pAdvisorSystem->Activate(true);
    m_pSteerManager->Activate(true);
    m_pUnitSelection->Activate(true);
    m_pTreeManager->Activate(true);
    m_pWeatherManager->Activate(true);
    m_pBuildingAnimSys->Activate(true);
    m_pAutosaveManager->Activate(true);
    Toshi::TTask::OnActivate();
}

void AParkManager::OnDeactivate()
{
    m_pParkEventSystem->Activate(false);
    m_pResearchManager->Activate(false);
    m_pAwardManager->Activate(false);
    m_pFossilHuntManager->Activate(false);
    m_pAdvisorSystem->Activate(false);
    m_pSteerManager->Activate(false);
    m_pUnitSelection->Activate(false);
    m_pTreeManager->Activate(false);
    m_pWeatherManager->Activate(false);
    m_pBuildingAnimSys->Activate(false);
    m_pAutosaveManager->Activate(false);
    Toshi::TTask::OnDeactivate();
}

void AParkManager::Pause(bool pause)
{
    bool changed;
    if (pause)
    {
        changed = m_iPauseCount == 0;
        m_iPauseCount++;
    }
    else
    {
        changed = m_iPauseCount == 1;
        m_iPauseCount--;
        if (m_iPauseCount < 0)
        {
            m_iPauseCount = 0;
        }
    }
    if (changed)
    {
        AUnitManager::GetUnitManager()->Activate(!pause);
        m_pParkEventSystem->Activate(!pause);
        m_pResearchManager->Activate(!pause);
        m_pAwardManager->Activate(!pause);
        m_pFossilHuntManager->Activate(!pause);
        m_pAdvisorSystem->Activate(!pause);
        m_pSteerManager->Activate(!pause);
        m_pUnitSelection->Activate(!pause);
        m_pWeatherManager->Activate(!pause);
        m_pBuildingAnimSys->Activate(!pause);
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->Activate(!pause);
        g_oTheApp.GetRootTask()->GetMissionController()->Pause(pause);
    }
}

Toshi::TLString AParkManager::GetParkStateDescriptionLabel(ParkState state)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    switch (state)
    {
    case 2:
        return locale->Get(0x2032);
    case 4:
        return locale->Get(0x2031);
    case 0:
    case 1:
    case 3:
        return locale->Get(0x202F);
    default:
        return locale->Get(0x202F);
    }
}

Toshi::TLString AParkManager::GetParkStateActionLabel(ParkState state)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    switch (state)
    {
    case 2:
        return locale->Get(0x202C);
    case 4:
        return locale->Get(0x202D);
    case 0:
    case 1:
    case 3:
        return locale->Get(0x202B);
    default:
        return locale->Get(0x202C);
    }
}

void AParkManager::ClearUIFlags(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, unsigned int flags)
{
    for (unsigned int z = z0; z < z1; z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (unsigned int x = x0; x < x1; x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            ClearUIFlags(x, z, flags);
        }
    }
}

void AParkManager::ResetFossilHunt()
{
    g_oTheApp.GetRootTask()->GetGameController()->SetInitialisePark(true);
    ADinoList* dinoList = m_pDNAManager->GetDinoList();
    int numDinoTypes = dinoList->GetNumDinoTypes();
    for (int i = 0; i < numDinoTypes; i++)
    {
        const_cast<ADinoInfo*>(dinoList->GetDinoInfo(i))->RemoveFromSelectedSet();
    }
    m_pFossilHuntManager->Activate(false);
    g_oTheApp.GetRootTask()->GetScheduler()->DestroyTask(*m_pFossilHuntManager);
    m_pFossilHuntManager = static_cast<AFossilHuntManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AFossilHuntManager::m_sClass, this));
    m_pFossilHuntManager->Create();
    m_pFossilHuntManager->Activate(true);
}

void AParkManager::ResetResearchManager()
{
    m_pResearchManager->Activate(false);
    g_oTheApp.GetRootTask()->GetScheduler()->DestroyTask(*m_pResearchManager);
    m_pResearchManager = static_cast<AResearchManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AResearchManager::m_sClass, this));
    m_pResearchManager->Create();
    m_pResearchManager->Activate(true);
}
