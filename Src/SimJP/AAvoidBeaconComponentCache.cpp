// AAvoidBeaconComponent: remembers the dinosaurs within the beacon's range.
#include "AAvoidBeaconComponent.h"
#include "ASteer.h"
#include "AUnit.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

extern float g_8c50ac;      // the range of the beacon

// The nodes of the last call wait in the second list, so that only the missing ones are allocated
void AAvoidBeaconComponent::RefreshUnitCache()
{
    unsigned int count = 0;
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(m_pOwner->m_pUnit->GetSteer().GetPosition(), g_8c50ac, count, false, 500, false, 0);
    while (!m_oUnitsInRange.IsEmpty())
    {
        m_unk38.InsertTail(m_oUnitsInRange.RemoveTail());
    }
    for (unsigned int i = 0; i < count; i++)
    {
        AUnit* unit = units[i].m_pUnit;
        if (unit->IsDinosaur() && !unit->IsUnitDead())
        {
            Toshi::TManagedPtr<AUnitProxy> proxy(unit->m_oProxy);
            AUnitProxyNode* node;
            if (!m_unk38.IsEmpty())
            {
                node = m_unk38.RemoveTail();
                node->m_oProxy = proxy;
            }
            else
            {
                node = new AUnitProxyNode(proxy);
            }
            m_oUnitsInRange.InsertTail(node);
        }
    }
}
