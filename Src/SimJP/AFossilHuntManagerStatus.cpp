// AFossilHuntManager: opens all hunting grounds.
#include "AFossilHuntManager.h"
#include "AFossilHuntGroundSet.h"

void AFossilHuntManager::ForceStatusOpen()
{
    for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator it = m_oGroundSets.Begin(); it != m_oGroundSets.End(); ++it)
    {
        it->ForceStatusOpen();
    }
}
