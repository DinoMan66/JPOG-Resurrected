// AParkEventSystem: the list of park events shown to the player.
#include "AParkEventSystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkEventSystem)

Toshi::TNodeList<AParkEventSystem::Folder>& AParkEventSystem::GetFolders()
{
    return m_oFolders;
}

AParkEventInfo* AParkEventSystem::GetParkEventInfo(int index)
{
    return &m_pParkEventInfos[index];
}

int AParkEventSystem::GetFolderCount() const
{
    return m_oFolders.Count();
}

AParkEventSystem* AParkEventSystem::GetParkEventSystem()
{
    return g_850084;
}

int AParkEventSystem::CountTotalMessages()
{
    int count = 0;
    for (Toshi::TNodeList<Folder>::Iterator it = m_oFolders.Begin(); it != m_oFolders.End(); ++it)
        count += it->m_oEvents.Count();
    return count;
}

bool AParkEventSystem::IsFolderSetEmpty() const
{
    if (!m_oFolders.IsEmpty())
        return false;
    return true;
}

void AParkEventSystem::AddFolder(Folder* folder)
{
    m_oFolders.InsertTail(folder);
    m_oFolderAddedEmitter.Throw(*folder);
}

void AParkEventSystem::AddLocationEvent(int type, const Toshi::TVector3& position)
{
    AddLocationEvent(type, position, NULL, 0);
}

void AParkEventSystem::AddEvent(int type, bool unk3, unsigned int unk4, float unk5)
{
    AddEvent(type, NULL, 0, unk3, unk4, unk5);
}

void AParkEventSystem::OnDeactivate()
{
    TTask::OnDeactivate();
}

void AParkEventSystem::OnActivate()
{
    TTask::OnActivate();
}

void AParkEventSystem::OnDestroy()
{
    TTask::OnDestroy();
}

bool AParkEventSystem::OnCreate()
{
    LoadEventInfo();
    return TTask::OnCreate();
}

// The ID of the park event with the given name, or 0 when there is none
int AParkEventSystem::EventNameToId(const Toshi::TPCString& name)
{
    for (int i = 0; i < 155; i++)
    {
        if (m_pParkEventInfos[i].m_oName == name)
        {
            return m_pParkEventInfos[i].m_iID;
        }
    }
    return 0;
}
