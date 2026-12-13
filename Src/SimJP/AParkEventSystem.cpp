// AParkEventSystem: the list of park events shown to the player.
#include "AParkEventSystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkEventSystem)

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
        count += it->m_unk20;
    return count;
}

bool AParkEventSystem::IsFolderSetEmpty() const
{
    if (m_oFolders.IsEmpty())
        return true;
    return false;
}

void AParkEventSystem::AddLocationEvent(int type, const Toshi::TVector3& position)
{
    AddLocationEvent(type, position, NULL, 0);
}
