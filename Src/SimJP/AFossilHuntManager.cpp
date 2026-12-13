// AFossilHuntManager: the fossil dig sites and teams.
#include "AFossilHuntManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntManager)

float AFossilHuntManager::GetBaseDigTime() const
{
    return m_fBaseDigTime;
}

int AFossilHuntManager::GetBaseCRPLevel() const
{
    return m_iBaseCRPLevel;
}

int AFossilHuntManager::GetMaxDinos() const
{
    return m_iMaxDinos;
}

void AFossilHuntManager::SetAllocatedTeams(int teams)
{
    m_iAllocatedTeams = teams;
}

void AFossilHuntManager::SetMaxTeams(int teams)
{
    m_iMaxTeams = teams;
}

int AFossilHuntManager::GetAllocatedTeams() const
{
    return m_iAllocatedTeams;
}

int AFossilHuntManager::GetMaxTeams() const
{
    return m_iMaxTeams;
}

Toshi::TNodeList<AFossilHuntRegion>& AFossilHuntManager::GetHuntGroundList()
{
    return m_oHuntGrounds;
}

float AFossilHuntManager::GetBonusCompensationFactor() const
{
    return 1.0f;
}

bool AFossilHuntManager::IsAtStartTeamSize()
{
    return g_8c5570 == m_iMaxTeams;
}

int AFossilHuntManager::GetIndexForHuntingGround(AFossilHuntGround* ground)
{
    int index = 0;
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        if (reinterpret_cast<AFossilHuntGround*>(it.Get()) == ground)
            return index;
        index++;
    }
    return -1;
}

AFossilHuntGround* AFossilHuntManager::GetHuntingGroundForIndex(int index)
{
    int i = 0;
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        if (i == index)
            return reinterpret_cast<AFossilHuntGround*>(it.Get());
        i++;
    }
    return NULL;
}

int AFossilHuntManager::GetHuntingGroundSetNumUnlocked() const
{
    int total = 0;
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
        total += it->m_iNumUnlocked;
    return total;
}

int AFossilHuntManager::GetHuntingGroundSetMaxUnlocked() const
{
    int total = 0;
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
        total += it->m_iMaxUnlocked;
    return total;
}

bool AFossilHuntManager::IsAllHuntingGroundSetsUnlocked() const
{
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
    {
        if (it->m_eStatus != static_cast<AFossilHuntGroundSet::Status>(3))
            return false;
    }
    return true;
}

bool AFossilHuntManager::IsAnyHuntingGroundSetsWaitingForUser() const
{
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
    {
        if (it->m_eStatus == static_cast<AFossilHuntGroundSet::Status>(2))
            return true;
    }
    return false;
}
