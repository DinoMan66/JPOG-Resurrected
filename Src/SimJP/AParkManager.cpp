// AParkManager: owner of the park's managers and of the game state.
#include "ASoundManager.h"
#include "AParkManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkManager)

void AParkManager::SetRecievedVisitorWarning()
{
    m_bRecievedVisitorWarning = true;
}

bool AParkManager::HasRecievedVisitorWarning()
{
    return m_bRecievedVisitorWarning;
}

bool AParkManager::SaveAsMission()
{
    return m_bSaveAsMission;
}

void AParkManager::SetIsNewGame(bool newGame)
{
    m_bNewGame = newGame;
}

bool AParkManager::IsNewGame()
{
    return m_bNewGame;
}

bool __stdcall AParkManager::DoesParkManagerExist()
{
    return ms_pInstance != 0;
}

AParkInfo* __stdcall AParkManager::GetParkInfo()
{
    return ms_pParkInfo;
}

APlayerInfo* __stdcall AParkManager::GetPlayerInfo()
{
    return ms_pPlayerInfo;
}

ACorporateInfo* __stdcall AParkManager::GetCorporateInfo()
{
    return ms_pCorporateInfo;
}

AParkTime* __stdcall AParkManager::GetParkTime()
{
    return ms_pParkTime;
}

ALensFlareGroupParticles* __stdcall AParkManager::GetGroupFlares()
{
    return ms_pGroupFlares;
}

AScriptMoveManager* __stdcall AParkManager::GetScriptMoveManager()
{
    return ms_pScriptMoveManager;
}

AMiniGameController* __stdcall AParkManager::GetMiniGameController()
{
    return ms_pMiniGameController;
}

AAmbientSoundManager* __stdcall AParkManager::GetAmbientSoundManager()
{
    return ms_pAmbientSoundManager;
}

ATriggerManager* __stdcall AParkManager::GetTriggerManager()
{
    return ms_pTriggerManager;
}

APhotoAlbum* __stdcall AParkManager::GetPhotoAlbum()
{
    return ms_pPhotoAlbum;
}

AEnvironmentManager* __stdcall AParkManager::GetEnvironmentManager()
{
    return ms_pEnvironmentManager;
}

ASteerInteractionManager* __stdcall AParkManager::GetSteerInteractionManager()
{
    return ms_pSteerInteractionManager;
}

AParkStatistics* __stdcall AParkManager::GetParkStats()
{
    return ms_pParkStats;
}

ASecurityManager* __stdcall AParkManager::GetSecurityManager()
{
    return ms_pSecurityManager;
}

AMinimap* __stdcall AParkManager::GetMiniMap()
{
    return ms_pMiniMap;
}

ASafariNetworkManager* __stdcall AParkManager::GetSafariNetworkManager()
{
    return ms_pSafariNetworkManager;
}

ABuildingAnimationSystem* __stdcall AParkManager::GetBuildingAnimSys()
{
    return ms_pBuildingAnimSys;
}

AFossilHuntManager* __stdcall AParkManager::GetFossilHuntManager()
{
    return ms_pFossilHuntManager;
}

AAwardManager* __stdcall AParkManager::GetAwardManager()
{
    return ms_pAwardManager;
}

AResearchManager* __stdcall AParkManager::GetResearchManager()
{
    return ms_pResearchManager;
}

AParkEventSystem* __stdcall AParkManager::GetParkEventSystem()
{
    return ms_pParkEventSystem;
}

ADNAManager* __stdcall AParkManager::GetDNAManager()
{
    return ms_pDNAManager;
}

AWeatherManager* __stdcall AParkManager::GetWeatherManager()
{
    return ms_pWeatherManager;
}

ATreeManager* __stdcall AParkManager::GetTreeManager()
{
    return ms_pTreeManager;
}

AWallManager* __stdcall AParkManager::GetWallManager()
{
    return ms_pWallManager;
}

ASimJPTerrain* __stdcall AParkManager::GetTerrain()
{
    return ms_pTerrain;
}

ASteerManager* __stdcall AParkManager::GetSteerManager()
{
    return ms_pSteerManager;
}

ATerrainSelection* __stdcall AParkManager::GetTerrainSelection()
{
    return ms_pTerrainSelection;
}

AUnitSelection* __stdcall AParkManager::GetUnitSelection()
{
    return ms_pUnitSelection;
}

ARoadNetwork* __stdcall AParkManager::GetRoadNetwork()
{
    return ms_pRoadNetwork;
}

bool AParkManager::IsTimeCritical() const
{
    return m_bTimeCritical;
}

void AParkManager::SetTimeCritical(bool critical)
{
    m_bTimeCritical = critical;
}

bool AParkManager::IsPaused() const
{
    return m_iPauseCount > 0;
}

float AParkManager::GetBuildingFlattenHeight()
{
    return m_fBuildingFlattenHeight;
}

float AParkManager::GetGameTimeScale()
{
    return m_fGameTimeScale;
}

bool AParkManager::IsDrawCollisionBoxesEnabled() const
{
    return m_bDrawCollisionBoxes;
}

void AParkManager::ToggleCollisionBoxes()
{
    m_bDrawCollisionBoxes = !m_bDrawCollisionBoxes;
}

AFloatHudElement* AParkManager::GetFloatHudElement()
{
    return m_pFloatHudElement;
}

void AParkManager::SetSaveAsMission(bool save)
{
    m_bSaveAsMission = save;
}

ARangerControllerList* AParkManager::GetRangerControllerList()
{
    return static_cast<ARangerControllerList*>(m_ppStaffControllerList[1]);
}

ACleanerControllerList* AParkManager::GetCleanerControllerList()
{
    return static_cast<ACleanerControllerList*>(m_ppStaffControllerList[0]);
}

AActualStaffControllerList* AParkManager::GetStaffControllerList(int type)
{
    return m_ppStaffControllerList[type];
}

AParkManager::ParkState AParkManager::GetToggleParkOpenClosedState()
{
    if (m_eParkState == 0 || m_eParkState == 1 || m_eParkState == 3 || m_eParkState == 4)
    {
        return static_cast<ParkState>(2);
    }
    if (m_eParkState == 2)
    {
        return static_cast<ParkState>(3);
    }
    return m_eParkState;
}

AParkManager::ParkState AParkManager::GetToggleParkEmergencyState()
{
    switch (m_eParkState)
    {
    case 2:
    case 3:
        return static_cast<ParkState>(4);
    case 4:
        return static_cast<ParkState>(2);
    case 0:
        return static_cast<ParkState>(0);
    default:
        return m_eParkState;
    }
}

bool AParkManager::ToggleParkEmergencyMode()
{
    return f5ce830(GetToggleParkEmergencyState());
}

bool AParkManager::ToggleParkOpenClosed()
{
    return f5ce830(GetToggleParkOpenClosedState());
}

void __stdcall AParkManager::SafePause(bool pause)
{
    if (ms_pInstance != 0)
    {
        ms_pInstance->f5cea20(pause);
    }
}

AParkManager::ParkState AParkManager::GetParkState() const
{
    return m_eParkState;
}

void AParkManager::CreateInitialStaff()
{
}

void AParkManager::CreateDebugIslaNubla()
{
}

bool AParkManager::IsEmergencyMode()
{
    if (m_eParkState == 0 || m_eParkState == 1 || m_eParkState == 2 || m_eParkState == 3 || m_eParkState == 4)
    {
        return true;
    }
    return false;
}

Toshi::TEmitter<AParkManager, AParkManager::ParkStateEvent>& AParkManager::GetParkStateEmitter()
{
    return m_oParkStateEmitter;
}

void AParkManager::StopParkEmergencySiren()
{
    if (m_iEmergencySiren != -1)
    {
        g_852d04->StopSound(m_iEmergencySiren);
        m_iEmergencySiren = -1;
    }
}
