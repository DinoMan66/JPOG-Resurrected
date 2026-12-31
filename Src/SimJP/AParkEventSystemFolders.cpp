// AParkEventSystem: saves and loads the folders and their messages.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkEventSystem.h"
#include "ASaveData.h"
#include "TSystem.h"
#include "TNewDelete.h"

bool AParkEventSystem::SerialiseFolders(ASaveData& data)
{
    Toshi::TCString section("Folder");
    Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin();
    data.PutValue("NumFolders", m_oFolders.Count());
    for (; it != m_oFolders.End(); ++it)
    {
        data.StartSubSection(section);
        data.PutValue("Priority", it->GetPriority());
        data.PutValue("Type", it->GetType());
        SerialiseMessages(data, it.Get());
        data.EndSubSection(section);
    }
    return true;
}

bool AParkEventSystem::SerialiseMessages(ASaveData& data, Folder* folder)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString section("Message");
    Toshi::TNodeList<AParkEvent>& events = folder->m_oEvents;
    Toshi::TNodeList<AParkEvent>::Iterator it = events.Begin();
    data.PutValue("NumEvents", events.Count());
    for (; it != events.End(); ++it)
    {
        data.StartSubSection(section);
        data.PutValue("Type", pool->Get(Toshi::TCString(it->GetClass().GetName())));
        it->Serialise(data);
        data.EndSubSection(section);
    }
    return true;
}

bool AParkEventSystem::DeserialiseFolders(ASaveData& data)
{
    Toshi::TCString section("Folder");
    m_oFolders.DeleteAll();
    m_oFolderRemovedEmitter.Throw(0);
    if (data.GetClassVersionMajor(m_sClass) < 2)
    {
        while (!data.IsEndOfSubSection())
        {
            int priority;
            int type;
            data.StartSubSection(section);
            data.GetValue("Priority", priority);
            data.GetValue("Type", type);
            Folder* folder = new Folder(priority, type);
            AddFolder(folder);
            DeserialiseMessages(data, folder);
            data.EndSubSection(section);
        }
    }
    else
    {
        int count;
        data.GetValue("NumFolders", count);
        for (int i = 0; i < count; i++)
        {
            int priority;
            int type;
            data.StartSubSection(section);
            data.GetValue("Priority", priority);
            data.GetValue("Type", type);
            Folder* folder = new Folder(priority, type);
            AddFolder(folder);
            DeserialiseMessages(data, folder);
            data.EndSubSection(section);
        }
    }
    return true;
}

bool AParkEventSystem::DeserialiseMessages(ASaveData& data, Folder* folder)
{
    Toshi::TCString section("Message");
    if (data.GetClassVersionMajor(m_sClass) < 2)
    {
        while (!data.IsEndOfSubSection())
        {
            data.StartSubSection(section);
            {
                Toshi::TPCString type;
                data.GetValue("Type", type);
                AParkEvent* event = static_cast<AParkEvent*>(Toshi::TClass::Find(type->GetString(0), &AParkEvent::m_sClass)->CreateObject());
                event->Deserialise(data);
                AddEventToFolder(event, folder);
            }
            data.EndSubSection(section);
        }
    }
    else
    {
        int count;
        data.GetValue("NumEvents", count);
        for (int i = 0; i < count; i++)
        {
            data.StartSubSection(section);
            {
                Toshi::TPCString type;
                data.GetValue("Type", type);
                const Toshi::TClass* eventClass = Toshi::TClass::Find(Toshi::TCString(type->GetString(0)), &AParkEvent::m_sClass);
                AParkEvent* event = static_cast<AParkEvent*>(eventClass->CreateObject());
                event->Deserialise(data);
                AddEventToFolder(event, folder);
            }
            data.EndSubSection(section);
        }
    }
    return true;
}
