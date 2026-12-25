// AFossilHuntDigSite: one dig at a fossil site.
#include "AFossilHuntDigSite.h"
#include "AFossilHuntGround.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "AFossilHuntManager.h"
#include "TMath.h"

extern int g_8c5564;     // the total rating of a perfect dig site (GetQuality divides by it)

extern int g_84f8e4;

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntDigSite)

void AFossilHuntDigSite::StartDeserialisation()
{
    g_84f8e4 = 0;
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

void AFossilHuntDigSite::EndAssignContent()
{
    int baseLevel = AParkManager::GetFossilHuntManager()->GetBaseCRPLevel();
    for (int i = 0; i < m_iNumContents - 1; i++)
    {
        m_aiContentRatings[i] = Toshi::TMath::Max(m_aiContentRatings[i], baseLevel);
    }
}

void AFossilHuntDigSite::StartAssignContent(int count)
{
    m_iNumContents = count + 1;
    m_aiContentRatings = new int[count + 1];
    for (int i = 0; i < count; i++)
    {
        m_aiContentRatings[i] = 0;
    }
    m_aiContentRatings[count] = m_unk54;
}

// How the contents compare with the best possible ones; only ratings above 1 count
float AFossilHuntDigSite::GetQuality() const
{
    int total = 0;
    for (int i = 0; i < m_pHuntGround->GetChosenDinos().m_count; i++)
    {
        if (m_aiContentRatings[i] > 1)
        {
            total += m_aiContentRatings[i];
        }
    }
    return static_cast<float>(total) / static_cast<float>(g_8c5564);
}
