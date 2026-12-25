// Destructors of managers and lists.
#include "AAnimationRepos.h"
#include "AAutoLoadingData.h"
#include "ADinoList.h"
#include "AInteriorPath.h"
#include "AParkStatistics.h"
#include "AScriptMoveManager.h"
#include "ASecurityManager.h"
#include "AUnitBehaviourMgr.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AFunctionMap.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"
#include "ASaveData.h"
#include "ARegisteredClasses.h"

AAnimationRepos::~AAnimationRepos()
{
    UnloadAllAnimations();
}

AAutoLoadingData::~AAutoLoadingData()
{
}

ADinoList::~ADinoList()
{
}

AInteriorNetwork::~AInteriorNetwork()
{
    for (int i = 0; i < m_iNumPaths; i++)
    {
        delete m_ppPaths[i];
    }
    if (m_ppPaths)
    {
        tfree(m_ppPaths);
    }
}

AScriptMoveManager::~AScriptMoveManager()
{
    ClearTransitions();
}

ASecurityManager::~ASecurityManager()
{
}

AUnitBehaviourMgr::~AUnitBehaviourMgr()
{
    delete m_pFunctions;
    delete m_pFSMs;
    delete m_pUnitFSMs;
}

AUnitFactory::~AUnitFactory()
{
}

ADirectivesList::~ADirectivesList()
{
    while (!IsEmpty())
    {
        DeleteDirective();
    }
}

ASaveData::~ASaveData()
{
    Destroy();
}

ABuildingAnimationSystem::~ABuildingAnimationSystem()
{
}
