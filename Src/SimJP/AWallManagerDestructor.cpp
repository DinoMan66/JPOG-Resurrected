// AWallManager: destruction.
#include "AWallManager.h"
#include "AGeom.h"
#include "APrimPlugins.h"
#include "AUnitManager.h"
#include "AWallUnitNode.h"
#include "TNewDelete.h"

AWallManager::~AWallManager()
{
    AWallUnitNode::DestroyStatics();
    g_850468 = 0;
    delete m_pCollisionPrim;
    delete m_pCollisionGeom;
    for (int i = 0; i < 4; i++)
    {
        SetSelectedWall(0, i);
    }
    delete[] m_pRenderBufs;
    AWallUnitNode* wall;
    while ((wall = m_oWallList.RemoveHead()) != 0)
    {
        delete wall;
    }
    delete[] m_pPostList;
    delete[] m_pFirstWalls;
    if (m_oWall.m_pUnit)
    {
        AUnitManager::GetUnitManager()->DestroyStandAloneUnit(m_oWall.m_pUnit);
        delete m_oWall.m_pUnit;
    }
    g_850464 = 0;
}
