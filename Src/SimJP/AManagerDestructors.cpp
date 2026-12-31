// Destructors of managers and lists.
#include <string.h>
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
#include "ADiseaseManager.h"
#include "ASoma.h"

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

ASaveData::ASaveData(bool unk)
    : m_eFileType(static_cast<SAVEFILE_TYPE>(1)), m_bClassVersionsAvailable(false), m_unk28(-1), m_unk2C(-1), m_iNumBinarySubFiles(0), m_pWriter(0),
      m_pReader(0), m_pHeaderBlock(0), m_pClassBlock(0), m_pDataBlock(0), m_pProperties(0), m_itCurValue(0), m_unk60(unk), m_oClassVersions(10), m_pNullFile(0),
      m_pFile(0), m_iGameYear(0), m_iGameMonth(0), m_iPlayerMoney(0), m_fParkRating(0.0f)
{
    memset(&m_oSaveDate, 0, sizeof(m_oSaveDate));
    m_unkB0 = 0;
    m_eLastError = static_cast<SAVEDATA_ERROR>(0);
    m_iMode = -1;
    m_iSaveSize = 0;
    m_unkA4 = 0;
    m_unkA8 = 0;
    m_unkAC = 0;
}

ASaveData::~ASaveData()
{
    Destroy();
}

ABuildingAnimationSystem::~ABuildingAnimationSystem()
{
}

ADiseaseManager::~ADiseaseManager()
{
}

ASoma::~ASoma()
{
}
