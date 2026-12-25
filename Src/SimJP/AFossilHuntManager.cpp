// AFossilHuntManager: the fossil dig sites and teams.
#include "AFossilHuntManager.h"
#include "ASaveData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFossilHuntManager)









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

bool AFossilHuntManager::Serialise(ASaveData& data)
{
    data.PutValue("MaxTeams", m_iMaxTeams);
    data.PutValue("AllocatedTeams", m_iAllocatedTeams);
    data.PutValue("MaxDinos", m_iMaxDinos);
    data.PutValue("BaseCRPLevel", m_iBaseCRPLevel);
    data.PutValue("BaseDigSiteTime", m_fBaseDigTime);
    data.PutValue("NumGrounds", m_oHuntGrounds.Count());
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        data.f5983d0(it.Get());
    }
    data.PutValue("NumSets", m_oGroundSets.Count());
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator set = m_oGroundSets.Begin(); set != m_oGroundSets.End(); ++set)
    {
        data.f598340(set.Get());
    }
    return true;
}
