// AResearchManager: saving.
#include "AResearchManager.h"
#include "AResearchItem.h"
#include "ASaveData.h"
#include "TCString.h"

bool AResearchManager::Serialise(ASaveData& data)
{
    Toshi::TCString section("Research");
    data.StartSubSection(section);
    if (m_pCurrentResearch != 0)
    {
        data.PutValue("CurrentItem", m_pCurrentResearch->GetUID());
        data.PutValue("CurrentStart", m_fCurrentStart);
        data.PutValue("CurrentCompletion", m_fCurrentCompletion);
    }
    else
    {
        data.PutValue("CurrentItem", 0);
        data.PutValue("CurrentStart", 0);
        data.PutValue("CurrentCompletion", 0);
    }
    data.PutValue("TeamSize", m_iTeamSize);
    SerialiseResearchList(data, "AvailableList", m_oAvailableItems);
    SerialiseResearchList(data, "CompletedList", m_oCompletedItems);
    data.EndSubSection(section);
    return true;
}
