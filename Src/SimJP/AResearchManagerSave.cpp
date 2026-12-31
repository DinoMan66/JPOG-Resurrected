// AResearchManager: saving.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AResearchManager.h"
#include "AResearchItem.h"
#include "ASaveData.h"
#include "TCString.h"
#include "TNewDelete.h"

extern float g_8c4d0c;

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

bool AResearchManager::Deserialise(ASaveData& data)
{
    m_oNotAvailableItems.Append(m_oAvailableItems);
    m_oNotAvailableItems.Append(m_oCompletedItems);
    Toshi::TCString section("Research");
    data.StartSubSection(section);
    int currentItem;
    data.GetValue("CurrentItem", currentItem);
    data.GetValue("CurrentStart", m_fCurrentStart);
    data.GetValue("CurrentCompletion", m_fCurrentCompletion);
    data.GetValue("TeamSize", m_iTeamSize);
    if (currentItem == 0)
    {
        m_pCurrentResearch = 0;
    }
    else
    {
        m_pCurrentResearch = FindItemByUID(currentItem);
    }
    m_fResearchRate = m_iTeamSize * g_8c4d0c;
    DeserialiseResearchList(data, "AvailableList", m_oAvailableItems);
    DeserialiseResearchList(data, "CompletedList", m_oCompletedItems);
    for (Toshi::TNodeList<AResearchItem>::Iterator notAvailable = m_oNotAvailableItems.Begin(); notAvailable != m_oNotAvailableItems.End(); ++notAvailable)
    {
        notAvailable->OnRetract(false);
    }
    for (Toshi::TNodeList<AResearchItem>::Iterator available = m_oAvailableItems.Begin(); available != m_oAvailableItems.End(); ++available)
    {
        available->OnAvailable(false);
    }
    for (Toshi::TNodeList<AResearchItem>::Iterator completed = m_oCompletedItems.Begin(); completed != m_oCompletedItems.End(); ++completed)
    {
        completed->OnReceive(false);
    }
    data.EndSubSection(section);
    return true;
}

// Three arrays: the names or the numbers of the items, how far they are and whether they are paid for
bool AResearchManager::SerialiseResearchList(ASaveData& data, const char* name, Toshi::TNodeList<AResearchItem>& list)
{
    data.PutValue("ArraySize", list.Count());
    if (list.Count() <= 0)
    {
        return true;
    }
    if (data.GetFileType() == 0)
    {
        Toshi::TPCString* names = new Toshi::TPCString[list.Count()];
        float* progress = new float[list.Count()];
        bool* paidFor = new bool[list.Count()];
        int index = 0;
        Toshi::TNodeList<AResearchItem>::Iterator it = list.Begin();
        while (it != list.End())
        {
            AResearchItem* item = it.Get();
            ++it;
            progress[index] = item->m_fProgress;
            paidFor[index] = item->m_bPaidFor;
            names[index++] = item->GetName();
        }
        data.PutValue(name, names, list.Count());
        data.PutValue(name, progress, list.Count());
        data.PutValue(name, paidFor, list.Count());
        delete[] names;
        delete[] progress;
        delete[] paidFor;
    }
    else
    {
        int* uids = new int[list.Count()];
        float* progress = new float[list.Count()];
        bool* paidFor = new bool[list.Count()];
        int index = 0;
        Toshi::TNodeList<AResearchItem>::Iterator it = list.Begin();
        while (it != list.End())
        {
            AResearchItem* item = it.Get();
            ++it;
            progress[index] = item->m_fProgress;
            paidFor[index] = item->m_bPaidFor;
            uids[index++] = item->GetUID();
        }
        data.PutValue(name, uids, list.Count());
        data.PutValue(name, progress, list.Count());
        data.PutValue(name, paidFor, list.Count());
        delete[] uids;
        delete[] progress;
        delete[] paidFor;
    }
    return true;
}
