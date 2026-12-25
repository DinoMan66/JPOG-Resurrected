// AParkManager: the destructor.
#include "AParkManager.h"
#include "AAmbientSoundManager.h"
#include "ADNAManager.h"
#include "AEnvironmentManager.h"
#include "AMission.h"
#include "AParkInfo.h"
#include "AParkStatistics.h"
#include "AParkTime.h"
#include "APhotoAlbum.h"
#include "APlayerInfo.h"
#include "ARoadNetwork.h"
#include "ASafariNetworkManager.h"
#include "AScriptMoveManager.h"
#include "ASecurityManager.h"
#include "ASimJPTerrain.h"
#include "AStaffController.h"
#include "ASteerInteractions.h"
#include "ATriggerManager.h"
#include "AWallManager.h"
#include "TNewDelete.h"

AParkManager::~AParkManager()
{
    delete m_pRoadNetwork;
    delete m_pWallManager;
    delete m_pParkStats;
    delete m_pDNAManager;
    delete m_pParkTime;
    delete m_pCorporateInfo;
    delete m_pPlayerInfo;
    delete m_pParkInfo;
    delete m_pSafariNetworkManager;
    delete m_pSecurityManager;
    delete m_pSteerInteractionManager;
    delete m_pEnvironManager;
    delete m_pPhotoAlbum;
    delete m_pTriggerManager;
    delete m_pScriptMoveManager;
    delete m_pMiniGameController;
    delete m_pSimJPTerrain;
    m_oStaffControllerLists.DeleteAll();
    m_pAmbSoundManager->Destroy();
    delete m_pAmbSoundManager;
    s_pThisObject = 0;
}
