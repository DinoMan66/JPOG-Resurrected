// AFossilHuntGround: its dig sites.
#include "TNewDelete.h"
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

// The dinosaur is taken from the optional ones; the last of them moves into its place
void AFossilHuntGround::AssignOptionalDinosaur(int index)
{
    int last = m_aOptionalDinos.Count() - 1;
    m_aChosenDinos.Add(m_aOptionalDinos[index]);
    if (index < last)
    {
        m_aOptionalDinos[index] = m_aOptionalDinos[last];
    }
    m_aOptionalDinos.SetCount(last);
}
