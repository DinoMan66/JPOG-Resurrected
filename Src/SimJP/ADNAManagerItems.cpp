// ADNAManager: the stored, queued and market items.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADNAManager.h"
#include "AParkEventSystem.h"
#include "ADNAItem.h"
#include "ADinoList.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "TMath.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern int g_8c563c;     // the most items on the market (UpdateFossilMarket)

extern AApplication g_oTheApp;

extern float g_8c52fc;

extern float g_8c5300;

extern float g_8c5314;

extern float g_8c5318;

extern float g_8c531c;

extern float g_8c5320;

Toshi::TGUITextureSection* ADNAManager::GetItemIcon(const ADNAItem* item)
{
    if (item->GetType() == 0)
    {
        ADinoConstants::DinoClass dinoClass = GetDinoList()->GetDinoInfo(item->GetDinoIndex())->GetDinoClass();
        ADinoConstants::DinoClassEatGroup group = static_cast<ADinoConstants::DinoClassEatGroup>(dinoClass == 3 || dinoClass == 2 ? 1 : 0);
        return GetFossilIcon(group, item->GetQuality());
    }
    switch (item->GetType())
    {
    case 1:
        return GetAmberIcon(g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 2));
    case 2:
        return m_unkAC8;
    case 3:
        return m_unkACC;
    case 4:
        return m_unkAD0;
    default:
        return m_apFossilIcons[0][0];
    }
}

bool ADNAManager::AddStoredItem(ADNAItem* item)
{
    if (IsStorageFull())
    {
        return false;
    }
    if (item == m_pSequenceItem)
    {
        StartSequencing(0);
    }
    if (item->GetList() == &m_oItemsQueued)
    {
        m_oItemsQueued.Remove(item);
    }
    m_oItemsStored.InsertTail(item);
    if (m_pSequenceItem == 0)
    {
        StartSequencing(ChooseNextSequencingItem());
    }
    AcquisitionEvent event;
    event.m_iChange = 1;
    m_oAcquisitionEmitter.Throw(event);
    if (IsStorageFull())
    {
        StorageFullChanged(true);
    }
    return true;
}

bool ADNAManager::Purchase(ADNAItem* item)
{
    if (IsStorageFull())
    {
        return false;
    }
    if (!AParkManager::GetPlayerInfo()->HaveCost(item->GetBuyValue(), static_cast<APlayerInfo::MoneyType>(6)))
    {
        return false;
    }
    m_oMarketItems.Remove(item);
    AddStoredItem(item);
    return true;
}

void ADNAManager::MoveUp(ADNAItem* item)
{
    ADNAItem* previous = item->Prev();
    if (previous != m_oItemsQueued.End())
    {
        m_oItemsQueued.Remove(item);
        m_oItemsQueued.InsertBefore(previous, item);
    }
    else
    {
        StartSequencing(item);
    }
}

void ADNAManager::Sell(ADNAItem* item)
{
    bool full = IsStorageFull();
    if (item == m_pSequenceItem)
    {
        StartSequencing(0);
    }
    item->GetList()->Remove(item);
    AParkManager::GetPlayerInfo()->EarnProfit(GetSellValue(item), static_cast<APlayerInfo::MoneyType>(3));
    ADinoConstants::ItemType type = item->GetType();
    float minimum = g_8c52fc;
    float maximum = g_8c5300;
    m_afMarketPriceScale[type] += g_oTheApp.GetRootTask()->GetRandom().GetFloatMinMax(g_8c5314, g_8c5318);
    Toshi::TMath::Clip(m_afMarketPriceScale[type], minimum, maximum);
    if (m_pSequenceItem == 0)
    {
        StartSequencing(ChooseNextSequencingItem());
    }
    AcquisitionEvent event;
    event.m_iChange = -1;
    m_oAcquisitionEmitter.Throw(event);
    delete item;
    if (full && !IsStorageFull())
    {
        StorageFullChanged(false);
    }
}

void ADNAManager::Sequence(ADNAItem* item)
{
    bool full = IsStorageFull();
    m_oItemsStored.Remove(item);
    m_oItemsQueued.InsertTail(item);
    if (m_pSequenceItem == 0)
    {
        StartSequencing(ChooseNextSequencingItem());
    }
    if (full && !IsStorageFull())
    {
        StorageFullChanged(false);
    }
}

Toshi::TLString ADNAManager::GetSellPriceDescription(ADNAItem* item)
{
    ADinoConstants::ItemType type = item->GetType();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString text;
    if (m_afMarketPriceScale[type] < g_8c531c)
    {
        text = locale->Get(0x2028);
    }
    else if (m_afMarketPriceScale[type] > g_8c5320)
    {
        text = locale->Get(0x202A);
    }
    else
    {
        text = locale->Get(0x2029);
    }
    return text;
}

void ADNAManager::RemoveOldestItem(Toshi::TNodeList<ADNAItem>& items)
{
    Toshi::TNodeList<ADNAItem>::Iterator it = items.Begin();
    ADNAItem* oldest = it.Get();
    float oldestTime = oldest->GetExpiryTime();
    ++it;
    while (it != items.End())
    {
        float time = it->GetExpiryTime();
        if (time < oldestTime)
        {
            oldestTime = time;
            oldest = it.Get();
        }
        ++it;
    }
    items.Remove(oldest);
    delete oldest;
}

void ADNAManager::SellAllFossils(Toshi::TNodeList<ADNAItem>& items, const ADinoInfo* dinosaur, int& count, int& value)
{
    Toshi::TNodeList<ADNAItem>::Iterator it = items.Begin();
    while (it != items.End())
    {
        ADNAItem* item = it.Get();
        ++it;
        if (item->GetType() == 0 && dinosaur == GetDinoList()->GetDinoInfo(item->GetDinoIndex()))
        {
            count++;
            value += GetSellValue(item);
            Sell(item);
        }
    }
}

void ADNAManager::SerialiseItems(ASaveData& data, Toshi::TNodeList<ADNAItem>& items, char* name)
{
    data.StartSubSection(name);
    data.PutValue("ListSize", items.Count());
    for (Toshi::TNodeList<ADNAItem>::Iterator it = items.Begin(); it != Toshi::TNodeList<ADNAItem>::Iterator(items.End()); ++it)
    {
        data.StartSubSection("DNAItem");
        it->Serialise(data);
        data.EndSubSection("DNAItem");
    }
    data.EndSubSection(name);
}

void ADNAManager::DeserialiseItems(ASaveData& data, Toshi::TNodeList<ADNAItem>& items, char* name)
{
    data.StartSubSection(name);
    int size = 0;
    data.GetValue("ListSize", size);
    for (int i = 0; i < size; i++)
    {
        data.StartSubSection("DNAItem");
        ADNAItem* item = new ADNAItem;
        item->Deserialise(data);
        items.InsertTail(item);
        data.EndSubSection("DNAItem");
    }
    data.EndSubSection(name);
}

ADNAItem* ADNAManager::ChooseNextSequencingItem()
{
    if (m_unkA8C)
    {
        if (m_oItemsStored.IsEmpty())
        {
            return 0;
        }
        return m_oItemsStored.Head();
    }
    if (m_oItemsQueued.IsEmpty())
    {
        return 0;
    }
    return m_oItemsQueued.Head();
}

Toshi::TGUITextureSection* ADNAManager::GetFossilIcon(ADinoConstants::DinoClassEatGroup eatGroup, ADinoConstants::ItemScore score)
{
    int group = eatGroup == 0 ? 0 : 1;
    switch (score)
    {
    case 0:
    case 1:
        return m_apFossilIcons[group][0];
    case 2:
        return m_apFossilIcons[group][1];
    case 3:
    case 4:
    case 5:
        return m_apFossilIcons[group][2];
    }
    return m_apFossilIcons[0][0];
}

void ADNAManager::RemoveMarketFossils(const ADinoInfo* dinoInfo)
{
    int count = 0;
    for (Toshi::TNodeList<ADNAItem>::Iterator it = m_oMarketItems.Begin(); it != m_oMarketItems.End();)
    {
        ADNAItem* item = it.Get();
        ++it;
        if (item->GetType() == 0 && dinoInfo == GetDinoList()->GetDinoInfo(item->GetDinoIndex()))
        {
            count++;
            delete m_oMarketItems.Remove(item);
        }
    }
    if (count > 0)
    {
        MarketUpdateEvent event;
        event.m_iChange = -count;
        m_oMarketUpdateEmitter.Throw(event);
    }
}

// Puts new items on the market. Fossils of a species that is already complete are not offered.
void ADNAManager::UpdateFossilMarket(int count)
{
    if (GetDinoList()->GetNumIncompleteDinoTypes() == 0)
    {
        return;
    }
    ADNAManager* manager = AParkManager::GetDNAManager();
    ADinoList* dinoList = manager->GetDinoList();
    for (int i = 0; i < count; i++)
    {
        ADNAItem* item = new ADNAItem;
        item->Create(*dinoList);
        if ((item->m_eType == 0 || item->m_eType == 1) && dinoList->GetDinoInfo(item->m_iDinoIndex)->GetAmountDNA() < 100)
        {
            while (m_oMarketItems.Count() >= g_8c563c)
            {
                RemoveOldestItem(m_oMarketItems);
            }
            m_oMarketItems.InsertTail(item);
        }
        else
        {
            delete item;
        }
    }
    AParkManager::GetParkEventSystem()->AddEvent(0x61, false, 0, 0.0f);
    MarketUpdateEvent event;
    event.m_iChange = count;
    m_oMarketUpdateEmitter.Throw(&event);
}
