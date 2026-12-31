// AMissionController::SetObjectiveCount: makes the objectives of the current mission and looks up their texts.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMissionController.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TLString.h"
#include "TPString.h"

void AMissionController::SetObjectiveCount(int count)
{
    m_iNumObjectives = count;
    delete[] m_pObjectives;
    m_pObjectives = new AObjectiveInfo[count];
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (int i = 0; i < count; i++)
    {
        m_pObjectives[i].m_bComplete = false;
        m_pObjectives[i].m_sNameTag = FindObjectiveName(i);
        m_pObjectives[i].m_sTipTag = FindObjectiveTip(i);
        m_pObjectives[i].m_strName = locale->Get(m_pObjectives[i].m_sNameTag);
        m_pObjectives[i].m_strTip = locale->Get(m_pObjectives[i].m_sTipTag);
        m_pObjectives[i].m_bHasParameters = false;
        // The description tags are "Mission_<file name>_OD<objective>", with "_<page>" after it when there are several pages
        Toshi::TCString tag("Mission_");
        tag.Concat(m_pMissions[m_iMission].m_sFileName.Mid(0, m_pMissions[m_iMission].m_sFileName.Length() - 4), -1);
        tag.Format("%s_OD%d", tag.GetString(0), i + 1);
        if (pool->IsPresent(tag) == true)
        {
            m_pObjectives[i].m_iNumPages = 1;
            m_pObjectives[i].m_asDescriptionTags[0] = pool->Get(tag);
            m_pObjectives[i].m_astrDescriptions[0] = locale->Get(tag);
        }
        else
        {
            Toshi::TCString page;
            int number = 1;
            while (true)
            {
                page.Format("%s_%d", tag.GetString(0), number);
                if (!pool->IsPresent(page))
                {
                    break;
                }
                m_pObjectives[i].m_asDescriptionTags[number - 1] = pool->Get(page);
                m_pObjectives[i].m_astrDescriptions[number - 1] = locale->Get(page);
                number++;
            }
            m_pObjectives[i].m_iNumPages = number - 1;
        }
    }
}
