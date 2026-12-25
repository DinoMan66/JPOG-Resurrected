// AWallUnitNode: removing what stands at the post.
#include "AWallUnitNode.h"
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitBuilding.h"
#include "TNewDelete.h"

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

void __stdcall AWallUnitNode::DestroyStatics()
{
    AUnitManager::GetUnitManager()->DestroyStandAloneUnit(sm_pPT1Unit);
    delete sm_pPT1Unit;
    sm_pPT1Unit = 0;
    AUnitManager::GetUnitManager()->DestroyStandAloneUnit(sm_pPT2Unit);
    delete sm_pPT2Unit;
    sm_pPT2Unit = 0;
    AUnitManager::GetUnitManager()->DestroyStandAloneUnit(sm_pPT3Unit);
    delete sm_pPT3Unit;
    sm_pPT3Unit = 0;
}
