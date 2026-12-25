// AFossilHuntManager: finding and updating the hunting grounds and their sets.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFossilHuntManager.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"

AFossilHuntGround* AFossilHuntManager::FindHuntingGround(const Toshi::TPCString& name)
{
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        if (it->GetName() == name)
        {
            return static_cast<AFossilHuntGround*>(it.Get());
        }
    }
    return 0;
}

AFossilHuntGroundSet* AFossilHuntManager::FindHuntingGroundSet(const Toshi::TPCString& name)
{
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
    {
        if (it->GetName() == name)
        {
            return it.Get();
        }
    }
    return 0;
}

AFossilHuntGroundSet* AFossilHuntManager::FindHuntingGroundSetForGround(AFossilHuntGround* ground)
{
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
    {
        if (it->IsGroundInSet(ground))
        {
            return it.Get();
        }
    }
    return 0;
}

bool AFossilHuntManager::AreAllUnlockedSitesExhausted() const
{
    Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin();
    bool exhausted = false;
    for (; it != m_oHuntGrounds.End(); ++it)
    {
        AFossilHuntGround* ground = static_cast<AFossilHuntGround*>(it.Get());
        if (ground->IsUnlocked())
        {
            if (!ground->IsExhausted())
            {
                return false;
            }
            exhausted = true;
        }
    }
    return exhausted;
}

void AFossilHuntManager::SetDiggingEnabled(bool enabled)
{
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        static_cast<AFossilHuntGround*>(it.Get())->SetDiggingEnabled(enabled);
    }
}

bool AFossilHuntManager::OnUpdate(float deltaTime)
{
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        static_cast<AFossilHuntGround*>(it.Get())->OnUpdate(deltaTime);
    }
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator setIt = m_oGroundSets.Begin(); setIt != m_oGroundSets.End(); ++setIt)
    {
        setIt->OnUpdate(deltaTime);
    }
    return Toshi::TTask::OnUpdate(deltaTime);
}
