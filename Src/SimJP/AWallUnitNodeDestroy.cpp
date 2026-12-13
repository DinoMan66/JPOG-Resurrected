// AWallUnitNode: removing what stands at the post.
#include "AWallUnitNode.h"
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitBuilding.h"

extern AUnitManager* g_84c3e0;

void AWallUnitNode::Destroy()
{
    if (m_pUnit)
    {
        g_84c3e0->DestroyStandAloneUnit(m_pUnit);
        delete m_pUnit;
        m_pUnit = 0;
    }
    if (m_pAddonUnit)
    {
        g_84c3e0->DestroyUnit(m_pAddonUnit);
        m_pAddonUnit = 0;
    }
}
