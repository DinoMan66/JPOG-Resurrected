// ASafariPoint: finding the gate again after loading.
#include "ASafariPoint.h"
#include "AParkManager.h"
#include "AUnitBuilding.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "TNewDelete.h"

void ASafariPoint::RelinkGateAnimation()
{
    AWallUnitNode* gate = AParkManager::GetWallManager()->GetClosestAddon(m_oPosition.GetVector3XZ(), 0x20);
    if (gate)
    {
        AUnitBuilding* unit = gate->GetAddonUnit();
        for (Toshi::TNodeList<ASafariAnimationLink>::Iterator it = m_oAnimationLinks.Begin(); it != Toshi::TNodeList<ASafariAnimationLink>::Iterator(m_oAnimationLinks.End()); ++it)
        {
            it->m_oUnit = unit->m_oProxy;
        }
    }
    else
    {
        m_oAnimationLinks.RemoveAll();
    }
}
