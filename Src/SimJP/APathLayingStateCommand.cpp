// APathLayingState: the commands while a path is laid.
#include "APathLayingState.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ARootTask.h"
#include "ASimJPHeightField.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "AStateClasses.h"
#include "ATacMapState.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

extern int g_8c54fc;        // what one piece of road costs

bool APathLayingState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x87:
        TransferControl(new ATacMapState());
        return true;
    case 0x71:
        if (ARoadNetwork::AreUnderRoadLimit())
        {
            if ((m_usFlags & 1) == 1)
            {
                APlayerInfo* playerInfo = AParkManager::GetPlayerInfo();
                ACamera* camera = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera();
                ARoadNetwork* roadNetwork = ARoadNetwork::GetRoadNetwork();
                if ((m_usFlags & 0xA) == 0xA)
                {
                    // A road that ends where it starts would be a single piece in the middle of nowhere
                    if (m_oCursorPosition.IsEqual(m_oStartPosition)
                        && !roadNetwork->GetRoadPoint(static_cast<unsigned int>(m_oCursorPosition.x), static_cast<unsigned int>(m_oCursorPosition.y)))
                    {
                        ASoundManager::GetInstance()->PlaySound(11);
                    }
                    else
                    {
                        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(10);
                        playerInfo->HaveCost(m_sCost, static_cast<APlayerInfo::MoneyType>(8));
                        AParkManager::GetRoadNetwork()->CreateRoad(m_oStartPosition, m_oCursorPosition);
                        m_oStartPosition = m_oCursorPosition;
                        m_usFlags = 5;
                        DestroyAllPathDecals();
                        LockToCenter(camera->GetFocalPoint(), 100.0f);
                        if (m_unkE0)
                        {
                            m_unkE0 = false;
                            m_oHUDState.SetContextCommands(
                                static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C),
                                static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
                        }
                    }
                }
                else if (m_sCost > playerInfo->GetPlayerMoney())
                {
                    m_oHUDState.SetHintMessage(Toshi::TSystem::GetLocale()->Get(0x1407), 3.0f);
                    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
                    ASoundManager::GetInstance()->PlaySound(542);
                }
                else if (m_oCursorPosition.IsEqual(m_oStartPosition)
                         && !roadNetwork->GetRoadPoint(static_cast<unsigned int>(m_oCursorPosition.x), static_cast<unsigned int>(m_oCursorPosition.y)))
                {
                    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(10);
                    playerInfo->HaveCost(g_8c54fc, static_cast<APlayerInfo::MoneyType>(8));
                    ARoadPoint* roadPoint = AParkManager::GetRoadNetwork()->CreateRoadPoint(m_oStartPosition, true);
                    g_oTheApp.GetRootTask()->GetGameController()->GetParkManager();
                    static_cast<ASimJPHeightField*>(AParkManager::GetTerrain()->GetHeightField())->LevelSquareRegion(
                        Toshi::TVector2(roadPoint->m_oPosition.m_sX, roadPoint->m_oPosition.m_sY), 8, 8,
                        AParkManager::GetParkManager()->GetBuildingFlattenHeight(), ASimJPHeightField::sm_fDefaultDeformRatio, 0.0f);
                    AParkManager::GetRoadNetwork()->ConnectRoadPointToNeighbours(roadPoint);
                    roadPoint->BuildDecals();
                    m_usFlags = 5;
                    DestroyAllPathDecals();
                    LockToCenter(camera->GetFocalPoint(), 100.0f);
                }
                else
                {
                    ASoundManager::GetInstance()->PlaySound(11);
                }
            }
            else if ((m_usFlags & 4) == 4)
            {
                m_oStartPosition = m_oCursorPosition;
                m_usFlags |= 1;
            }
            else
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
            }
        }
        else
        {
            g_oTheApp.GetRootTask()->GetGUISystem();
            m_oHUDState.SetHintMessage(Toshi::TSystem::GetLocale()->Get(0x203C), 0.0f);
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        }
        return true;
    case 0x72:
        m_usFlags &= ~1;
        DestroyAllPathDecals();
        return true;
    case 0x8C:
        m_usFlags &= ~1;
        DestroyAllPathDecals();
        TransferControl(new ADemolishState(8, false));
        return true;
    case 0x2B:
        RemoveSelf();
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
