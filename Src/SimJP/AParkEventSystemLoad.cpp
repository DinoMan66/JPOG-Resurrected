// AParkEventSystem::LoadEventInfo: reads Data/GUI/Events.ini.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_STRING_DTOR_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AParkEventSystem.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include <stdlib.h>

bool AParkEventSystem::LoadEventInfo()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TPCString priorityNames[3];
    priorityNames[0] = pool->Get("Low");
    priorityNames[1] = pool->Get("Medium");
    priorityNames[2] = pool->Get("High");
    Toshi::TPCString typeNames[11];
    typeNames[0] = pool->Get("Grant");
    typeNames[1] = pool->Get("Sattler");
    typeNames[2] = pool->Get("Wu");
    typeNames[3] = pool->Get("Arnold");
    typeNames[4] = pool->Get("Ludlow");
    typeNames[5] = pool->Get("Muldoon");
    typeNames[6] = pool->Get("Powers");
    typeNames[7] = pool->Get("Hammond");
    typeNames[AParkEventInfo::FOLDERTYPE_FILTER] = pool->Get("Virtual");
    Toshi::TPCString typeKey = pool->Get("type");
    Toshi::TPCString priorityKey = pool->Get("priority");
    Toshi::TPCString messageKey = pool->Get("message");
    Toshi::TPCString resetPeriodKey = pool->Get("reset_period");
    Toshi::TPCString paramKey = pool->Get("param");
    Toshi::TPCString dialogKey = pool->Get("dialog");
    Toshi::TPCString deleteKey = pool->Get("delete");
    Toshi::TPCString eventKey = pool->Get("event");
    Toshi::TPCString matchParamsKey = pool->Get("matchparams");
    Toshi::TPCString dataKey = pool->Get("Data");
    Toshi::TPCString lifetimeKey = pool->Get("lifetime");

    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load("Data/GUI/Events.ini", properties))
    {
        return false;
    }

    // the names first, because the events refer to each other
    m_pParkEventInfos = new AParkEventInfo[properties.GetPropertyCount()];
    int id = 0;
    Toshi::TQList<PProperties::PProperty>::Iterator it;
    for (it = properties.Begin(); it != properties.End(); ++it)
    {
        Toshi::TPCString name = it->GetName().GetName();
        if (name != dataKey)
        {
            AParkEventInfo& info = m_pParkEventInfos[id];
            info.m_oName = name;
            info.m_iID = id++;
            info.m_fNextTime = 0.0f;
            info.m_iNumOccurrences = 0;
        }
    }

    id = 0;
    for (it = properties.Begin(); it != properties.End(); ++it)
    {
        Toshi::TPCString name = it->GetName().GetName();
        if (name == dataKey)
        {
            const PPropertyValue* data = it->GetValue();
            if (!data->IsType(PPropertyValue::TYPE_PROPS))
            {
                continue;
            }
            const PPropertyValue* value = data->GetProperties()->GetRequiredProperty(lifetimeKey, PPropertyValue::TYPE_PROPS);
            if (!value)
            {
                continue;
            }
            const PProperties* lifetimes = value->GetProperties();
            for (int priority = 0; priority < 3; priority++)
            {
                const PPropertyValue* lifetime = lifetimes->GetRequiredProperty(priorityNames[priority], PPropertyValue::TYPE_INT);
                if (lifetime)
                {
                    ms_fMessageLifeTime[priority] = static_cast<float>(lifetime->GetInteger());
                }
            }
            continue;
        }

        AParkEventInfo& info = m_pParkEventInfos[id];
        const PPropertyValue* eventValue = it->GetValue();
        if (eventValue->IsType(PPropertyValue::TYPE_ARRAY))
        {
            // the short form: type, priority and message
            PPropertyValueArray& values = *eventValue->GetArray();
            info.m_iType = FindStringIndex(values[0].GetTPCString(), typeNames, 11);
            info.m_iPriority = FindStringIndex(values[1].GetTPCString(), priorityNames, 3);
            info.m_aMessages.SetCapacity(1);
            info.m_aMessages.Add(AParkEventInfo::Message(1, locale->Get(values[2].GetTPCString())));
        }
        else if (eventValue->IsType(PPropertyValue::TYPE_PROPS))
        {
            const PProperties* eventProperties = eventValue->GetProperties();
            const PPropertyValue* value = eventProperties->GetRequiredProperty(typeKey, PPropertyValue::TYPE_TPCSTRING);
            if (value)
            {
                info.m_iType = FindStringIndex(value->GetTPCString(), typeNames, 11);
            }
            else
            {
                info.m_iType = 0;
            }
            value = eventProperties->GetRequiredProperty(priorityKey, PPropertyValue::TYPE_TPCSTRING);
            if (value)
            {
                info.m_iPriority = FindStringIndex(value->GetTPCString(), priorityNames, 3);
            }
            else
            {
                info.m_iPriority = 0;
            }

            // message(n) is the text of the event the n-th time that it happens
            const PProperties::PProperty* property;
            Toshi::TQList<PProperties::PProperty>::Iterator propertyIt;
            int numMessages = 0;
            propertyIt = eventProperties->Begin();
            while (eventProperties->FindProperty(messageKey, propertyIt))
            {
                numMessages++;
            }
            info.m_aMessages.SetCapacity(numMessages);
            propertyIt = eventProperties->Begin();
            while ((property = eventProperties->FindProperty(messageKey, propertyIt)) != 0)
            {
                const PPropertyName& messageName = property->GetName();
                int occurrence;
                if (messageName.GetSubName()->IsEmpty())
                {
                    occurrence = 1;
                }
                else
                {
                    occurrence = atoi(messageName.GetSubName()->GetString(0));
                }
                Toshi::TLString text;
                if (property->GetValue()->IsType(PPropertyValue::TYPE_TPCSTRING))
                {
                    text = locale->Get(property->GetValue()->GetTPCString());
                }
                else if (property->GetValue()->IsType(PPropertyValue::TYPE_TLSTRING))
                {
                    text = property->GetValue()->GetTLString();
                }
                else
                {
                    continue;
                }
                info.m_aMessages.Add(AParkEventInfo::Message(occurrence, text));
            }

            value = eventProperties->GetOptionalProperty(resetPeriodKey, PPropertyValue::TYPE_FLOAT);
            if (value)
            {
                info.m_fInterval = value->GetFloat();
            }
            value = eventProperties->GetOptionalProperty(lifetimeKey, PPropertyValue::TYPE_INT);
            if (value)
            {
                info.m_fLifetime = value->GetFloat();
            }
            else
            {
                info.m_fLifetime = ms_fMessageLifeTime[info.m_iPriority];
            }
            value = eventProperties->GetOptionalProperty(dialogKey, PPropertyValue::TYPE_TPCSTRING);
            if (value)
            {
                info.m_pDialogClass = Toshi::TClass::Find(value->GetTPCString()->GetString(0), 0);
            }

            // param(n) is the n-th value of the message, from one
            int numParams = 0;
            propertyIt = eventProperties->Begin();
            while (eventProperties->FindProperty(paramKey, propertyIt))
            {
                numParams++;
            }
            info.m_aParams.SetCount(numParams);
            propertyIt = eventProperties->Begin();
            while ((property = eventProperties->FindProperty(paramKey, propertyIt)) != 0)
            {
                const PPropertyName& paramName = property->GetName();
                if (!paramName.GetSubName()->IsEmpty())
                {
                    int index = atoi(paramName.GetSubName()->GetString(0));
                    if (property->GetValue()->IsType(PPropertyValue::TYPE_TPCSTRING))
                    {
                        info.m_aParams[index - 1] = Toshi::TSystem::GetWStringPool()->Get(
                            Toshi::TWString(property->GetValue()->GetTPCString()->GetString(0)).GetString(0));
                    }
                    else if (property->GetValue()->IsType(PPropertyValue::TYPE_ARRAY)
                             && property->GetValue()->GetArray()->CanBeTypeArray(PPropertyValue::TYPE_TLSTRING, -1))
                    {
                        info.m_aParams[index - 1].SetArray(property->GetValue()->GetArray());
                    }
                }
            }

            // the events whose waiting messages this one removes
            propertyIt = eventProperties->Begin();
            while ((property = eventProperties->FindProperty(deleteKey, propertyIt)) != 0)
            {
                if (property->GetValue()->IsType(PPropertyValue::TYPE_PROPS))
                {
                    const PProperties* filterProperties = property->GetValue()->GetProperties();
                    value = filterProperties->GetRequiredProperty(eventKey, PPropertyValue::TYPE_TPCSTRING);
                    if (!value)
                    {
                        continue;
                    }
                    int event = EventNameToId(value->GetTPCString());
                    if (event == -1)
                    {
                        continue;
                    }
                    AParkEventFilter* filter = new AParkEventFilter(event);
                    value = filterProperties->GetOptionalProperty(matchParamsKey, PPropertyValue::TYPE_ARRAY);
                    if (value)
                    {
                        const PPropertyValueArray& params = *value->GetArray();
                        if (!params.CanBeTypeArray(PPropertyValue::TYPE_INT, -1))
                        {
                            continue;
                        }
                        filter->m_aParams.SetCount(params.Count());
                        for (int i = 0; i < params.Count(); i++)
                        {
                            filter->m_aParams[i] = params[i].GetInteger() - 1;
                        }
                    }
                    info.m_oFilters.InsertTail(filter);
                }
                else if (property->GetValue()->IsType(PPropertyValue::TYPE_ARRAY))
                {
                    PPropertyValueArray& events = *property->GetValue()->GetArray();
                    if (events.CanBeTypeArray(PPropertyValue::TYPE_TPCSTRING, -1))
                    {
                        for (int i = 0; i < events.Count(); i++)
                        {
                            int event = EventNameToId(events[i].GetTPCString());
                            if (event == -1)
                            {
                                break;
                            }
                            info.m_oFilters.InsertTail(new AParkEventFilter(event));
                        }
                    }
                }
            }
        }
        id++;
    }
    return true;
}
