// AFossilHuntGround: its dig sites.
#include "AFossilHuntGround.h"
#include "AFossilHuntDigSite.h"

bool AFossilHuntGround::IsExhausted() const
{
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oDigSites.Begin(); it != m_oDigSites.End(); ++it)
    {
        if (!static_cast<AFossilHuntDigSite*>(it.Get())->IsExhausted())
        {
            return false;
        }
    }
    return true;
}

int AFossilHuntGround::GetTotalAllocatedTeams() const
{
    int teams = 0;
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oDigSites.Begin(); it != m_oDigSites.End(); ++it)
    {
        teams += static_cast<AFossilHuntDigSite*>(it.Get())->GetAllocatedTeams();
    }
    return teams;
}
