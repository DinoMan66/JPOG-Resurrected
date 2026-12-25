// AParkEventSystem: the filters that remove outdated events, and the sounds of the events.
#include "AParkEventSystem.h"
#include "AParkEventUnit.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

int AParkEventSystem::FindStringIndex(const Toshi::TPCString& name, Toshi::TPCString* names, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (name == names[i])
        {
            return i;
        }
    }
    return 0;
}

void AParkEventSystem::PlayEventSound(AParkEvent* event)
{
    ASoundManager* sounds = g_oApplication.GetRootTask()->GetSoundSystem();
    int priority = event->m_pInfo->m_iPriority;
    switch (event->m_pInfo->m_iType)
    {
    case 0:
        if (priority == 2)
        {
            sounds->PlaySound(0x220);
        }
        else
        {
            sounds->PlaySound(0x21F);
        }
        break;
    case 1:
        if (priority == 2)
        {
            sounds->PlaySound(0x222);
        }
        else
        {
            sounds->PlaySound(0x221);
        }
        break;
    case 2:
        if (priority == 2)
        {
            sounds->PlaySound(0x224);
        }
        else
        {
            sounds->PlaySound(0x223);
        }
        break;
    case 3:
        if (priority == 2)
        {
            sounds->PlaySound(0x228);
        }
        else
        {
            sounds->PlaySound(0x227);
        }
        break;
    case 4:
        if (priority == 2)
        {
            sounds->PlaySound(0x22C);
        }
        else
        {
            sounds->PlaySound(0x22B);
        }
        break;
    case 5:
        if (priority == 2)
        {
            sounds->PlaySound(0x226);
        }
        else
        {
            sounds->PlaySound(0x225);
        }
        break;
    case 6:
        if (priority == 2)
        {
            sounds->PlaySound(0x228);
        }
        else
        {
            sounds->PlaySound(0x227);
        }
        break;
    case 7:
        if (priority == 2)
        {
            sounds->PlaySound(0x22A);
        }
        else
        {
            sounds->PlaySound(0x229);
        }
        break;
    }
}

void AParkEventSystem::ApplyFilter(AParkEventInfo* info, const PPropertyValue* values)
{
    for (Toshi::TNodeList<AParkEventFilter>::Iterator it = info->m_oFilters.Begin(); it != info->m_oFilters.End(); ++it)
    {
        ApplyFilter(info, values, it.Get());
    }
}

void AParkEventSystem::ApplyFilter(AParkEventInfo* info, const PPropertyValue* values, AParkEventFilter* filter)
{
    Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin();
    while (it != m_oFolders.End())
    {
        Folder* folder = it.Get();
        ++it;
        Toshi::TNodeList<AParkEvent>::Iterator eventIt = folder->m_oEvents.Begin();
        while (eventIt != folder->m_oEvents.End())
        {
            AParkEvent* event = eventIt.Get();
            ++eventIt;
            if (event->m_pInfo->m_iID == filter->m_iEventID)
            {
                bool isMatch = true;
                for (int i = 0; i < filter->m_aParams.Count(); i++)
                {
                    int param = filter->m_aParams[i];
                    if (event->GetParam(param) != values[param])
                    {
                        isMatch = false;
                        break;
                    }
                }
                if (isMatch)
                {
                    RemoveEvent(event);
                }
            }
        }
    }
}

void AParkEventSystem::ApplyFilter(AParkEventInfo* info, const PPropertyValue* values, Toshi::TManagedPtr<AUnitProxy> unit)
{
    for (Toshi::TNodeList<AParkEventFilter>::Iterator it = info->m_oFilters.Begin(); it != info->m_oFilters.End(); ++it)
    {
        ApplyFilter(info, values, unit, it.Get());
    }
}

void AParkEventSystem::ApplyFilter(AParkEventInfo* info, const PPropertyValue* values, Toshi::TManagedPtr<AUnitProxy> unit, AParkEventFilter* filter)
{
    Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin();
    while (it != m_oFolders.End())
    {
        Folder* folder = it.Get();
        ++it;
        Toshi::TNodeList<AParkEvent>::Iterator eventIt = folder->m_oEvents.Begin();
        while (eventIt != folder->m_oEvents.End())
        {
            AParkEvent* event = eventIt.Get();
            ++eventIt;
            if (event->m_pInfo->m_iID == filter->m_iEventID && event->IsA(AParkEventUnit::m_sClass) &&
                unit == static_cast<AParkEventUnit*>(event)->GetUnit())
            {
                bool isMatch = true;
                for (int i = 0; i < filter->m_aParams.Count(); i++)
                {
                    int param = filter->m_aParams[i];
                    if (event->GetParam(param) != values[param])
                    {
                        isMatch = false;
                        break;
                    }
                }
                if (isMatch)
                {
                    RemoveEvent(event);
                }
            }
        }
    }
}
