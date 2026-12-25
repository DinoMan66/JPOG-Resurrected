// AFossilHuntDigSite: allowing digging.
#include "AFossilHuntDigSite.h"

void AFossilHuntDigSite::SetDiggingEnabled(bool enabled)
{
    if (enabled == m_bDiggingEnabled)
    {
        return;
    }
    if (enabled)
    {
        int teams = m_iAllocatedTeams;
        m_iAllocatedTeams = 0;
        m_bDiggingEnabled = true;
        SetAllocatedTeams(teams);
    }
    else
    {
        m_fDigProgress = GetCurrentProgress();
        m_bDiggingEnabled = false;
    }
}
