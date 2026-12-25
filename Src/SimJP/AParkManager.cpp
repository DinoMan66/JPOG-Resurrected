// AParkManager: owner of the park's managers and of the game state.
#include "ASoundManager.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"
#include "AWallManager.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkManager)

void AParkManager::SetRecievedVisitorWarning()
{
    m_bRecievedVisitorWarning = true;
}

bool AParkManager::HasRecievedVisitorWarning()
{
    return m_bRecievedVisitorWarning;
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
    return s_pThisObject != 0;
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
    return static_cast<ARangerControllerList*>(m_oStaffControllerLists[1]);
}

ACleanerControllerList* AParkManager::GetCleanerControllerList()
{
    return static_cast<ACleanerControllerList*>(m_oStaffControllerLists[0]);
}

AActualStaffControllerList* AParkManager::GetStaffControllerList(int type)
{
    return m_oStaffControllerLists[type];
}

AParkManager::ParkState AParkManager::GetToggleParkOpenClosedState()
{
    switch (m_eParkState)
    {
    case 0:
    case 1:
    case 3:
    case 4:
        return static_cast<ParkState>(2);
    case 2:
        return static_cast<ParkState>(3);
    default:
        return m_eParkState;
    }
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
        break;
    }
    return m_eParkState;
}

bool AParkManager::ToggleParkEmergencyMode()
{
    return SetParkState(GetToggleParkEmergencyState());
}

bool AParkManager::ToggleParkOpenClosed()
{
    return SetParkState(GetToggleParkOpenClosedState());
}

void __stdcall AParkManager::SafePause(bool pause)
{
    if (s_pThisObject != 0)
    {
        s_pThisObject->Pause(pause);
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
    switch (m_eParkState)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        return false;
    case 4:
        return true;
    default:
        return false;
    }
}

Toshi::TEmitter<AParkManager, AParkManager::ParkStateEvent>& AParkManager::GetParkStateEmitter()
{
    return m_oParkStateEmitter;
}

void AParkManager::StopParkEmergencySiren()
{
    if (m_iEmergencySiren != -1)
    {
        ASoundManager::GetInstance()->StopSound(m_iEmergencySiren);
        m_iEmergencySiren = -1;
    }
}

// One of two emergency announcements, chosen at random
void AParkManager::PlayEmergencyVO()
{
    Toshi::TRandom random = g_oApplication.GetRootTask()->GetRandom();
    ASoundManager* soundManager = ASoundManager::GetInstance();
    if (random.GetInt(0, 100) < 50)
    {
        soundManager->PlaySound(0x219);
    }
    else
    {
        soundManager->PlaySound(0x21c);
    }
}

void AParkManager::CreateInitialEnclosure()
{
    AWallManager* wallManager = GetWallManager();
    Toshi::TVector3 start(542.0f, 0.0f, 623.0f);
    Toshi::TVector3 end(254.0f, 0.0f, 911.0f);
    wallManager->CreateWall(static_cast<AWallManager::WALLSIZE>(2), start, end, 1.8f);
}
