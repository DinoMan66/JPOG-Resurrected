// AResearchManager: moving the items from list to list.
#include "AResearchManager.h"
#include "AApplication.h"
#include "AFeatureInfo.h"
#include "AResearchItem.h"
#include "ARootTask.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"

extern AApplication g_oTheApp;

extern float g_8c4d0c;

void AResearchManager::UpdateItems()
{
    bool newResearch = false;
    Toshi::TNodeList<AResearchItem>::Iterator it = m_oNotAvailableItems.Begin();
    while (it != m_oNotAvailableItems.End())
    {
        AResearchItem* item = it.Get();
        ++it;
        if (item->AreRequirementsSatisfied())
        {
            if (item->GetTimeCost() == 0)
            {
                GiveItem(item, true);
            }
            else
            {
                MakeAvailableItem(item);
                newResearch = true;
            }
        }
    }
    if (newResearch == true)
    {
        NewResearchAvailableEvent event;
        m_oNewResearchEmitter.Throw(event);
    }
}

void AResearchManager::MakeAvailableItem(AResearchItem* item)
{
    if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAllowed(item->GetName()) == true)
    {
        if (item->GetList() == &m_oNotAvailableItems)
        {
            m_oNotAvailableItems.Remove(item);
            m_oAvailableItems.InsertTail(item);
            item->OnAvailable(true);
        }
    }
}

void AResearchManager::GiveItem(AResearchItem* item, bool notify)
{
    if (item->GetList() == &m_oAvailableItems)
    {
        m_oAvailableItems.Remove(item);
        m_oCompletedItems.InsertTail(item);
        item->OnReceive(notify);
    }
    else if (item->GetList() == &m_oNotAvailableItems)
    {
        m_oNotAvailableItems.Remove(item);
        m_oCompletedItems.InsertTail(item);
        item->OnReceive(notify);
    }
}

void AResearchManager::SetTeamSize(int size)
{
    if (size != m_iTeamSize && size >= m_iMinTeamSize && size <= m_iMaxTeamSize)
    {
        m_iTeamSize = size;
        SetResearchRate(size * g_8c4d0c);
    }
}

AResearchItem* AResearchManager::FindItemByUID(int uid) const
{
    AResearchItem* item = FindItemByUID(uid, m_oNotAvailableItems);
    if (item)
    {
        return item;
    }
    item = FindItemByUID(uid, m_oAvailableItems);
    if (item)
    {
        return item;
    }
    item = FindItemByUID(uid, m_oCompletedItems);
    if (item)
    {
        return item;
    }
    return 0;
}

bool __stdcall AResearchManager::OnUnitCreation(AResearchManager* manager, AUnitManager* unitManager, AUnitManager::AUnitCreationEvent* event)
{
    if (event->m_pUnit->GetTypeInfo()->m_uiNumUnits == 1)
    {
        manager->UpdateItems();
    }
    Toshi::TNodeList<AResearchItem>::Iterator it = manager->m_oCompletedItems.Begin();
    while (it != manager->m_oCompletedItems.End())
    {
        AResearchItem* item = it.Get();
        ++it;
        item->OnApplyToUnit(event->m_pUnit);
    }
    return true;
}

bool __stdcall AResearchManager::OnFeatureChange(AResearchManager* manager, AFeatureInfo* features, AFeatureInfo::FeatureChangeEvent* event)
{
    AResearchItem* item = manager->FindItemByName(event->m_oName);
    if (item && (event->m_uiFlags & 1))
    {
        manager->GiveItem(item, false);
        manager->UpdateItems();
    }
    return true;
}

void AResearchManager::CheatGiveAllResearch()
{
    if (m_pCurrentResearch)
    {
        GiveItem(m_pCurrentResearch, true);
        m_pCurrentResearch = 0;
    }
    Toshi::TNodeList<AResearchItem>::Iterator it = m_oNotAvailableItems.Begin();
    while (it != m_oNotAvailableItems.End())
    {
        AResearchItem* item = it.Get();
        ++it;
        GiveItem(item, false);
    }
    it = m_oAvailableItems.Begin();
    while (it != m_oAvailableItems.End())
    {
        AResearchItem* item = it.Get();
        ++it;
        GiveItem(item, false);
    }
}
