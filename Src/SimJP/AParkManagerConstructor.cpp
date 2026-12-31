// AParkManager: the constructor. It makes the objects and the tasks of a park.
#include "AParkManager.h"
#include "AAmbientSoundManager.h"
#include "AApplication.h"
#include "AAwardItem.h"
#include "ADinoVetControllerList.h"
#include "ADNAManager.h"
#include "AEnvironmentManager.h"
#include "AFossilHuntManager.h"
#include "AMission.h"
#include "AParkEventSystem.h"
#include "AParkInfo.h"
#include "AParkStatistics.h"
#include "AParkTime.h"
#include "APhotoAlbum.h"
#include "APlayerInfo.h"
#include "ARegisteredClasses.h"
#include "AResearchManager.h"
#include "ARoadNetwork.h"
#include "ASafariNetworkManager.h"
#include "AScriptMoveManager.h"
#include "ASecurityManager.h"
#include "ASimJPTerrain.h"
#include "AStaffController.h"
#include "ASteerInteractions.h"
#include "ASteerManager.h"
#include "ATerrainSelection.h"
#include "ATreeManager.h"
#include "ATriggerManager.h"
#include "AUnitSelection.h"
#include "AWallManager.h"
#include "AWeatherManager.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

AParkManager::AParkManager()
    : m_bDrawCollisionBoxes(false), m_bTimeCritical(false), m_iPauseCount(0), m_oStaffControllerLists(10), m_bPlayedOpenMovie(false),
      m_bNewGame(true), m_unk86(false), m_bSaveAsMission(false), m_bRecievedVisitorWarning(false), m_oParkStateEmitter(this)
{
    m_pUnitSelection = 0;
    m_pTerrainSelection = 0;
    m_pWallManager = 0;
    m_pTreeManager = 0;
    m_pWeatherManager = 0;
    m_pSteerManager = 0;
    m_pAdvisorSystem = 0;
    m_pParkEventSystem = 0;
    m_pResearchManager = 0;
    m_pAwardManager = 0;
    m_pFossilHuntManager = 0;
    m_pSimJPTerrain = 0;
    m_pParkStats = 0;
    m_pDNAManager = 0;
    m_pBuildingAnimSys = 0;
    m_pParkTime = 0;
    m_pCorporateInfo = 0;
    m_pPlayerInfo = 0;
    m_pParkInfo = 0;
    m_pSafariNetworkManager = 0;
    m_pMiniMap = 0;
    m_pSecurityManager = 0;
    m_pSteerInteractionManager = 0;
    m_pEnvironManager = 0;
    m_pRoadNetwork = 0;
    m_pPhotoAlbum = 0;
    s_pThisObject = this;
    m_fGameTimeScale = 1.0f;
    m_fBuildingFlattenHeight = 1.8f;
    m_pRoadNetwork = new ARoadNetwork();
    g_oTheApp.GetKernel()->LoadInterface("SimJPTerrain");
    m_pSimJPTerrain = static_cast<ASimJPTerrain*>(Toshi::TClass::Find("ASimJPTerrain", 0)->CreateObject());
    m_pDNAManager = new ADNAManager();
    m_pParkEventSystem = static_cast<AParkEventSystem*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AParkEventSystem::m_sClass, this));
    m_pAdvisorSystem = static_cast<AAdvisorSystem*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AAdvisorSystem::m_sClass, this));
    m_pSteerManager = static_cast<ASteerManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ASteerManager::m_sClass, this));
    m_pResearchManager = static_cast<AResearchManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AResearchManager::m_sClass, this));
    m_pAwardManager = static_cast<AAwardManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AAwardManager::m_sClass, this));
    m_pFossilHuntManager = static_cast<AFossilHuntManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AFossilHuntManager::m_sClass, this));
    m_pWallManager = new AWallManager();
    m_pTreeManager = static_cast<ATreeManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ATreeManager::m_sClass, this));
    m_pWeatherManager = static_cast<AWeatherManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AWeatherManager::m_sClass, this));
    m_pParkStats = new AParkStatistics();
    m_pUnitSelection = static_cast<AUnitSelection*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AUnitSelection::m_sClass, this));
    m_pTerrainSelection = static_cast<ATerrainSelection*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ATerrainSelection::m_sClass, this));
    m_pBuildingAnimSys = static_cast<ABuildingAnimationSystem*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ABuildingAnimationSystem::m_sClass, this));
    m_pParkTime = new AParkTime();
    m_pCorporateInfo = new ACorporateInfo();
    m_pPlayerInfo = new APlayerInfo();
    m_pParkInfo = new AParkInfo();
    m_pSafariNetworkManager = new ASafariNetworkManager();
    m_pSecurityManager = new ASecurityManager();
    m_pSteerInteractionManager = new ASteerInteractionManager();
    m_pEnvironManager = new AEnvironmentManager();
    m_pPhotoAlbum = new APhotoAlbum();
    m_pTriggerManager = new ATriggerManager();
    m_pScriptMoveManager = new AScriptMoveManager();
    m_pAutosaveManager = static_cast<AAutosaveManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AAutosaveManager::m_sClass, this));
    m_pMiniGameController = new AMiniGameController();
    m_pAmbSoundManager = new AAmbientSoundManager();
    m_oStaffControllerLists.Add(new ACleanerControllerList());
    m_oStaffControllerLists.Add(new ARangerControllerList());
    m_oStaffControllerLists.Add(new ADinoVetControllerList());
    m_eParkState = static_cast<ParkState>(0);
    m_iEmergencySiren = -1;
}
