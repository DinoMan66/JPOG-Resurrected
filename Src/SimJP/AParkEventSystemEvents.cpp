// AParkEventSystem: adds events, and keeps them in folders by their type.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkEventSystem.h"
#include "AParkEventLocation.h"
#include "AParkEventUnit.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ARegisteredClasses.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TMath.h"

void AParkEventSystem::AddEvent(int type, const PPropertyValue* values, int count, bool unk3, unsigned int unk4, float unk5)
{
    AParkEventInfo* info = &m_pParkEventInfos[type];
    if (info->m_iType != AParkEventInfo::FOLDERTYPE_FILTER)
    {
        if (g_oApplication.GetRootTask()->GetFeatureInfo()->IsFeatureAllowed(info->m_oName) == true)
        {
            info->m_iNumOccurrences++;
            info->m_fNextTime = AParkManager::GetParkTime()->GetTotalParkTime() + info->m_fInterval;
            Toshi::TLString message = ComputeEventMessage(*info);
            if (!message->IsEmpty())
            {
                AddEvent(new AParkEvent(info, message, AParkManager::GetParkTime()->GetTotalParkTime(), values, count));
            }
        }
    }
    else
    {
        ApplyFilter(info, values);
    }
}

void AParkEventSystem::AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit)
{
    AddUnitEvent(event, unit, 0, 0);
}

void AParkEventSystem::AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue& parameter)
{
    PPropertyValue values[1];
    values[0] = parameter;
    AddUnitEvent(event, unit, values, 1);
}

void AParkEventSystem::AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue& value1, const PPropertyValue& value2)
{
    PPropertyValue values[2];
    values[0] = value1;
    values[1] = value2;
    AddUnitEvent(event, unit, values, 2);
}

void AParkEventSystem::AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue& value1, const PPropertyValue& value2, const PPropertyValue& value3)
{
    PPropertyValue values[3];
    values[0] = value1;
    values[1] = value2;
    values[2] = value3;
    AddUnitEvent(event, unit, values, 3);
}

void AParkEventSystem::AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue* values, int count)
{
    if (g_oApplication.GetRootTask()->GetGameController()->AreGameSystemsDisabled(0x80))
    {
        return;
    }
    AParkEventInfo* info = &m_pParkEventInfos[event];
    if (info->m_iType != AParkEventInfo::FOLDERTYPE_FILTER)
    {
        info->m_iNumOccurrences++;
        info->m_fNextTime = AParkManager::GetParkTime()->GetTotalParkTime() + info->m_fInterval;
        Toshi::TLString message = ComputeEventMessage(*info);
        if (!message->IsEmpty())
        {
            AddEvent(new AParkEventUnit(info, message, AParkManager::GetParkTime()->GetTotalParkTime(), values, count, unit));
        }
    }
    else
    {
        ApplyFilter(info, values, unit);
    }
}

void AParkEventSystem::AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue& value)
{
    PPropertyValue values[1];
    values[0] = value;
    AddLocationEvent(type, position, values, 1);
}

void AParkEventSystem::AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue& value1, const PPropertyValue& value2)
{
    PPropertyValue values[2];
    values[0] = value1;
    values[1] = value2;
    AddLocationEvent(type, position, values, 2);
}

void AParkEventSystem::AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue& value1, const PPropertyValue& value2, const PPropertyValue& value3)
{
    PPropertyValue values[3];
    values[0] = value1;
    values[1] = value2;
    values[2] = value3;
    AddLocationEvent(type, position, values, 3);
}

void AParkEventSystem::AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue* values, int count)
{
    if (g_oApplication.GetRootTask()->GetGameController()->AreGameSystemsDisabled(0x80))
    {
        return;
    }
    AParkEventInfo* info = &m_pParkEventInfos[type];
    info->m_iNumOccurrences++;
    info->m_fNextTime = AParkManager::GetParkTime()->GetTotalParkTime() + info->m_fInterval;
    Toshi::TLString message = ComputeEventMessage(*info);
    if (!message->IsEmpty())
    {
        AddEvent(new AParkEventLocation(info, message, AParkManager::GetParkTime()->GetTotalParkTime(), values, count, position));
    }
}

void AParkEventSystem::RemoveEvent(AParkEvent* event)
{
    Folder* folder = FindParentFolder(event);
    folder->m_oEvents.Remove(event);
    if (folder->m_oEvents.IsEmpty())
    {
        RemoveFolder(folder);
    }
    else if (event->m_pInfo->m_iPriority == folder->m_iPriority)
    {
        int priority = 0;
        for (Toshi::TNodeList<AParkEvent>::Iterator it = folder->m_oEvents.Begin(); it != folder->m_oEvents.End(); ++it)
        {
            priority = Toshi::TMath::Max(it->m_pInfo->GetPriority(), priority);
        }
        folder->m_iPriority = priority;
    }
    m_oEventRemovedEmitter.Throw(*event);
    delete event;
}

void AParkEventSystem::RemoveAllEvents()
{
    Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin();
    while (it != Toshi::TNodeList<Folder>::Iterator(m_oFolders.End()))
    {
        Folder* folder = it.Get();
        ++it;
        if (folder)
        {
            RemoveFolder(folder);
        }
    }
    m_oEventRemovedEmitter.Throw(0);
}

void AParkEventSystem::RemoveFolder(Folder* folder)
{
    m_oFolderRemovedEmitter.Throw(*folder);
    delete m_oFolders.Remove(folder);
}

void AParkEventSystem::FindEventIndex(AParkEvent* event, int& index, int& count)
{
    Folder* folder = FindParentFolder(event);
    Toshi::TNodeList<AParkEvent>::Iterator it = folder->m_oEvents.Begin();
    Toshi::TNodeList<AParkEvent>::Iterator end = folder->m_oEvents.End();
    count = folder->m_oEvents.Count();
    int i = 1;
    for (; it != end; ++it)
    {
        if (it == event)
        {
            index = i;
            return;
        }
        i++;
    }
    index = -1;
}

int AParkEventSystem::CountUnreadMessages()
{
    int count = 0;
    for (Toshi::TNodeList<Folder>::Iterator folder = m_oFolders.Begin(); folder != m_oFolders.End(); ++folder)
    {
        for (Toshi::TNodeList<AParkEvent>::Iterator it = folder->m_oEvents.Begin(); it != folder->m_oEvents.End(); ++it)
        {
            if (!it->m_bRead)
            {
                count++;
            }
        }
    }
    return count;
}

Toshi::TLString AParkEventSystem::ComputeEventMessage(AParkEventInfo& info)
{
    Toshi::TLString message;
    int i;
    for (i = 0; i < info.m_aMessages.Count(); i++)
    {
        if (info.m_aMessages[i].m_iOccurrence == info.m_iNumOccurrences)
        {
            message = info.m_aMessages[i].m_oText;
            break;
        }
    }
    // after the last message, the text comes again each time its number divides the count
    if (i == info.m_aMessages.Count())
    {
        if (info.m_iNumOccurrences % info.m_aMessages[i - 1].m_iOccurrence == 0)
        {
            message = info.m_aMessages[i - 1].m_oText;
        }
    }
    return message;
}

void AParkEventSystem::AddFolder(Folder* folder)
{
    m_oFolders.InsertTail(folder);
    m_oFolderAddedEmitter.Throw(*folder);
}

void AParkEventSystem::AddEvent(AParkEvent* event)
{
    if (g_oApplication.GetRootTask()->GetGameController()->AreGameSystemsDisabled(0x80))
    {
        delete event;
        return;
    }
    ApplyFilter(event->m_pInfo, event->m_pParams);
    if (event->m_pInfo->m_iType == AParkEventInfo::FOLDERTYPE_FILTER)
    {
        delete event;
        return;
    }
    Folder* folder = FindMatchingFolder(event);
    if (folder)
    {
        AddEventToFolder(event, folder);
    }
    else
    {
        folder = new Folder(event->m_pInfo->m_iPriority, event->m_pInfo->m_iType);
        AddEventToFolder(event, folder);
        AddFolder(folder);
    }
    if (AParkManager::GetParkTime()->GetTotalParkTime() > 0.1f)
    {
        PlayEventSound(event);
    }
    m_oEventAddedEmitter.Throw(*event);
}

AParkEventSystem::Folder* AParkEventSystem::FindMatchingFolder(AParkEvent* event)
{
    for (Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin(); it != m_oFolders.End(); ++it)
    {
        if (event->CanShareFolder(it->m_oEvents.Head()))
        {
            return it.Get();
        }
    }
    return 0;
}

AParkEventSystem::Folder* AParkEventSystem::FindParentFolder(AParkEvent* event)
{
    for (Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin(); it != m_oFolders.End(); ++it)
    {
        if (&it->m_oEvents == event->GetList())
        {
            return it.Get();
        }
    }
    return 0;
}

void AParkEventSystem::AddEventToFolder(AParkEvent* event, Folder* folder)
{
    if (event->m_pInfo->GetPriority() > folder->GetPriority())
    {
        folder->m_iPriority = event->m_pInfo->GetPriority();
    }
    // the most important events come first, and the latest of them before the others
    for (Toshi::TNodeList<AParkEvent>::Iterator it = folder->m_oEvents.Begin(); it != folder->m_oEvents.End(); ++it)
    {
        if (event->m_pInfo->GetPriority() >= it->m_pInfo->GetPriority() && event->m_fTriggerTime >= it->m_fTriggerTime)
        {
            folder->m_oEvents.InsertBefore(it.Get(), event);
            return;
        }
    }
    folder->m_oEvents.InsertTail(event);
}
