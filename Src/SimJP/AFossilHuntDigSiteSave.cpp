// AFossilHuntDigSite: saving.
#include "AFossilHuntDigSite.h"
#include "ASaveData.h"

bool AFossilHuntDigSite::Serialise(ASaveData& data)
{
    data.PutValue("ContentRatings", m_aiContentRatings, m_iNumContents);
    data.PutValue("AllocatedTeams", m_iAllocatedTeams);
    data.PutValue("DigStartTime", m_fDigStartTime);
    data.PutValue("DigEndTime", m_fCompletionTime);
    data.PutValue("HaveDug", m_bHaveDug);
    data.PutValue("Position", m_oPosition);
    data.PutValue("m_psTextureName", m_oTextureName);
    data.PutValue("m_iMaxTeams", m_iMaxTeams);
    data.PutValue("m_fSiteCost", m_fSiteCost);
    int locationType = m_eLocationType;
    data.PutValue("m_eLocationType", locationType);
    data.PutValue("DigProgress", m_fDigProgress);
    data.PutValue("DiggingEnabled", m_bDiggingEnabled);
    return true;
}
