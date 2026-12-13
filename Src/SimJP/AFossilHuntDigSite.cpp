// AFossilHuntDigSite: one dig at a fossil site.
#include "AFossilHuntDigSite.h"
#include "TNewDelete.h"

extern int g_84f8e4;

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntDigSite)

bool AFossilHuntDigSite::IsDiggingEnabled() const
{
    return m_bDiggingEnabled;
}

bool AFossilHuntDigSite::HaveDug() const
{
    return m_bHaveDug;
}

AFossilHuntDigSite::LocationType AFossilHuntDigSite::GetLocationType() const
{
    return m_eLocationType;
}

float AFossilHuntDigSite::GetCompletionTime() const
{
    return m_fCompletionTime;
}

int AFossilHuntDigSite::GetAllocatedTeams() const
{
    return m_iAllocatedTeams;
}

int AFossilHuntDigSite::GetMaxTeams() const
{
    return m_iMaxTeams;
}

AFossilHuntGround* AFossilHuntDigSite::GetHuntGround() const
{
    return m_pHuntGround;
}

int* AFossilHuntDigSite::GetContentRatings()
{
    return m_aiContentRatings;
}

Toshi::TGUITextureSection* AFossilHuntDigSite::GetDigTexture() const
{
    return m_pDigTexture;
}

void AFossilHuntDigSite::StartDeserialisation()
{
    g_84f8e4 = 0;
}

Toshi::TPCString AFossilHuntDigSite::GetName() const
{
    return m_oName;
}

void AFossilHuntDigSite::AssignGold(int amount)
{
    m_aiContentRatings[m_iNumContents - 1] += amount;
}

void AFossilHuntDigSite::AssignContent(int content, int amount)
{
    m_aiContentRatings[content] += amount;
}

bool AFossilHuntDigSite::IsExhausted() const
{
    for (int i = 0; i < m_iNumContents; i++)
    {
        if (m_aiContentRatings[i] > 0)
        {
            return false;
        }
    }
    return true;
}
