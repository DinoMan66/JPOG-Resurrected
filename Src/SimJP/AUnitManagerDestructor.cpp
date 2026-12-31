// AUnitManager: the destructor.
#include "ATerritoryDecalUpdate.h"
#include "AUnitManager.h"
#include "ADiseaseManager.h"
#include "AFlockManager.h"
#include "AUnit.h"
#include "AUnitBehaviourMgr.h"
#include "AUnitIcons.h"
#include "AUnitNNManager.h"
#include "AVisitorInterface.h"
#include "TNewDelete.h"

AUnitManager::~AUnitManager()
{
    ms_pSingleton = 0;
    m_oTerritoryDecalUpdates.DeleteAll();
    if (m_pNNetManager)
    {
        delete m_pNNetManager;
        m_pNNetManager = 0;
    }
    if (m_pBehaviourManager)
    {
        delete m_pBehaviourManager;
        m_pBehaviourManager = 0;
    }
    if (m_pFlockManager)
    {
        delete m_pFlockManager;
        m_pFlockManager = 0;
    }
    if (m_pDiseaseManager)
    {
        delete m_pDiseaseManager;
        m_pDiseaseManager = 0;
    }
    if (m_pUnitIcons)
    {
        delete m_pUnitIcons;
        m_pUnitIcons = 0;
    }
    AVisitorInterface::LeaveInGameState();
}
