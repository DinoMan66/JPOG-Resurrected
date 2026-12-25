// AAwardManager: the lists of awards and the creators of their parts.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AAwardItem.h"
#include "AApplication.h"
#include "AAwardDinoInParkRequirement.h"
#include "AAwardTrophyEffect.h"
#include "AAwardVisitorEntryRequirement.h"
#include "AAwardVisitorSafetyRequirement.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

extern const char* g_840fc0[];

AAwardManager::AAwardManager()
    : m_oAwardEmitter(this), m_oRequirementCreators(10), m_oEffectCreators(10)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    for (int i = 0; i < 4; i++)
    {
        m_aoCategoryNames[i] = pool->Get(g_840fc0[i]);
    }
}

bool AAwardManager::Serialise(ASaveData& data)
{
    Toshi::TCString name("Award");
    data.StartSubSection(name);
    int* uids = new int[Toshi::TMath::Max(m_oAvailableItems.Count(), m_oCompletedItems.Count())];
    SerialiseAwardList(data, "CompletedList", m_oCompletedItems, uids);
    delete[] uids;
    data.EndSubSection(name);
    return true;
}

bool AAwardManager::SerialiseAwardList(ASaveData& data, const char* name, Toshi::TNodeList<AAwardItem>& items, int* uids)
{
    int* uid = uids;
    Toshi::TNodeList<AAwardItem>::Iterator it = items.Begin();
    while (it != items.End())
    {
        AAwardItem* item = it.Get();
        ++it;
        *uid = item->GetUID();
        uid++;
    }
    data.PutValue("ArraySize", items.Count());
    if (items.Count() > 0)
    {
        data.PutValue(name, uids, items.Count());
    }
    return true;
}

bool AAwardManager::Deserialise(ASaveData& data)
{
    m_oAvailableItems.Append(m_oCompletedItems);
    Toshi::TCString name("Award");
    data.StartSubSection(name);
    DeserialiseAwardList(data, "CompletedList", m_oCompletedItems);
    data.EndSubSection(name);
    return true;
}

bool AAwardManager::DeserialiseAwardList(ASaveData& data, const char* name, Toshi::TNodeList<AAwardItem>& items)
{
    int size;
    data.GetValue("ArraySize", size);
    if (size > 0)
    {
        int* uids = new int[size];
        data.GetValue(name, uids, size);
        for (int i = 0; i < size; i++)
        {
            AAwardItem* item = FindItemByUID(uids[i]);
            item->GetList()->Remove(item);
            items.InsertTail(item);
        }
        delete[] uids;
    }
    return true;
}

void AAwardManager::RegisterRequirement(const Toshi::TPCString& name, RequirementCreator creator)
{
    m_oRequirementCreators.FindKey(name);
    m_oRequirementCreators.Insert(name, creator);
}

AAwardRequirement* AAwardManager::CreateRequirement(const Toshi::TPCString& name, const PPropertyValue* value, AAwardItem* item)
{
    Toshi::TMap<Toshi::TPCString, RequirementCreator, Toshi::TPCString::Comparator>::Iterator it = m_oRequirementCreators.FindKey(name);
    if (!it.IsValid())
    {
        return 0;
    }
    return it->m_oValue(value, item, this);
}

void AAwardManager::RegisterEffect(const Toshi::TPCString& name, EffectCreator creator)
{
    m_oEffectCreators.FindKey(name);
    m_oEffectCreators.Insert(name, creator);
}

AAwardEffect* AAwardManager::CreateEffect(const Toshi::TPCString& name, const PPropertyValue* value, AAwardItem* item)
{
    Toshi::TMap<Toshi::TPCString, EffectCreator, Toshi::TPCString::Comparator>::Iterator it = m_oEffectCreators.FindKey(name);
    if (!it.IsValid())
    {
        return 0;
    }
    return it->m_oValue(value, item, this);
}

void AAwardManager::UpdateItems()
{
    Toshi::TNodeList<AAwardItem>::Iterator it = m_oAvailableItems.Begin();
    while (it != m_oAvailableItems.End())
    {
        AAwardItem* item = it.Get();
        ++it;
        if (item->AreRequirementsSatisfied())
        {
            GiveItem(item);
        }
    }
}

void AAwardManager::GiveItem(AAwardItem* item)
{
    if (item->GetList() == &m_oAvailableItems)
    {
        m_oAvailableItems.Remove(item);
        m_oCompletedItems.InsertTail(item);
        item->OnReceive();
    }
    else if (item->GetList() == &m_oCompletedItems)
    {
        item->OnReceive();
    }
}

void AAwardManager::CheatGiveAllAward()
{
    Toshi::TNodeList<AAwardItem>::Iterator it = m_oAvailableItems.Begin();
    while (it != m_oAvailableItems.End())
    {
        AAwardItem* item = it.Get();
        ++it;
        GiveItem(item);
    }
}

bool AAwardManager::OnCreate()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    RegisterRequirement(pool->Get("DinoInPark"), AAwardDinoInParkRequirement::Create);
    RegisterRequirement(pool->Get("VisitorSafety"), AAwardVisitorSafetyRequirement::Create);
    RegisterRequirement(pool->Get("VisitorEntry"), AAwardVisitorEntryRequirement::Create);
    RegisterEffect(pool->Get("Trophy"), AAwardTrophyEffect::Create);
    Load("Data/Awards.ini");
    if (g_oTheApp.GetRootTask()->IsCheatMode())
    {
        CheatGiveAllAward();
    }
    UpdateItems();
    return true;
}
