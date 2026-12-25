// AFossilHuntGroundMap: a new selection changes the actions.
#include "AFossilHuntGroundMap.h"
#include "AParkManager.h"
#include "AFossilHuntManager.h"
#include "AFossilHuntDigSite.h"
#include "ASoundManager.h"

void AFossilHuntGroundMap::SetSelectedRegion(AFossilHuntRegion* region)
{
    AFossilHuntRegionMap::SetSelectedRegion(region);
    UpdateWidgetActions();
}

AFossilHuntGroundMap* AFossilHuntGroundMap::Clone() const
{
    return new AFossilHuntGroundMap(*this);
}

bool AFossilHuntGroundMap::OnRemoveTeam()
{
    AFossilHuntManager* huntManager = AParkManager::GetFossilHuntManager();
    AFossilHuntDigSite* digSite = static_cast<AFossilHuntDigSite*>(m_pSelectedRegion);
    if (!digSite || digSite->GetAllocatedTeams() <= 0)
    {
        ASoundManager::GetInstance()->PlaySound(11);
    }
    else
    {
        ASoundManager::GetInstance()->PlaySound(6);
        huntManager->SetAllocatedTeams(huntManager->GetAllocatedTeams() - 1);
        digSite->SetAllocatedTeams(digSite->GetAllocatedTeams() - 1);
        UpdateWidgetActions();
    }
    return true;
}

bool AFossilHuntGroundMap::OnAddTeam()
{
    AFossilHuntManager* huntManager = AParkManager::GetFossilHuntManager();
    AFossilHuntDigSite* digSite = static_cast<AFossilHuntDigSite*>(m_pSelectedRegion);
    if (huntManager->GetAllocatedTeams() >= huntManager->GetMaxTeams() || !digSite || digSite->GetAllocatedTeams() >= digSite->GetMaxTeams())
    {
        ASoundManager::GetInstance()->PlaySound(11);
    }
    else
    {
        if (digSite->GetAllocatedTeams() == 0 && !digSite->HaveDug())
        {
            ASoundManager::GetInstance()->PlaySound(0);
        }
        else
        {
            ASoundManager::GetInstance()->PlaySound(6);
        }
        huntManager->SetAllocatedTeams(huntManager->GetAllocatedTeams() + 1);
        digSite->SetAllocatedTeams(digSite->GetAllocatedTeams() + 1);
        UpdateWidgetActions();
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(0), static_cast<ASoundManager::VOICETYPE>(6));
    }
    return true;
}
