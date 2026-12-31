// AWallLayingState: the commands while a wall is laid.
#define TVECTOR_USER_COPY
#include "AWallLayingState.h"
#include "AApplication.h"
#include "ABlockPath.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "AStateClasses.h"
#include "ATacMapState.h"
#include "AWallBlockPath.h"
#include "AWallManager.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Whether a terrain cell's flags say that a road covers it
static inline bool IsRoadFlag(unsigned int flags)      // name: guess
{
    return flags == ASimJPTerrain::s_uiRoad;
}

bool AWallLayingState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x71:
        if (m_bLaying)
        {
            if (!m_bCanAfford)
            {
                g_oTheApp.GetRootTask()->GetGUISystem();
                Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
                GetHUDState().SetHintMessage(locale->Get(0x1407), 0.0f);
                ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
                soundManager->PlaySound(11);
                soundManager->PlaySound(542);
                return true;
            }
            if (m_bTooManyWalls)
            {
                g_oTheApp.GetRootTask()->GetGUISystem();
                Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
                GetHUDState().SetHintMessage(locale->Get(0x203C), 0.0f);
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
                return true;
            }
            if (m_unkD5)
            {
                g_oTheApp.GetRootTask()->GetGUISystem();
                Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
                GetHUDState().SetHintMessage(locale->Get(0x1467), 0.0f);
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
                return true;
            }
            AWallManager* wallManager = AParkManager::GetWallManager();
            CalcCosts(true);
            if (wallManager->CreateWall(static_cast<AWallManager::WALLSIZE>(m_eWallSize), m_oPosition, m_oStartPosition, m_fWallHeight) == true)
            {
                AParkManager::GetPlayerInfo()->HaveCost(m_iCost, static_cast<APlayerInfo::MoneyType>(8));
                // The next wall starts where this one ends
                Toshi::TVector2 end(m_oStartPosition.x, m_oStartPosition.z);
                ABlockPath::MakePositionValid(end, AWallBlockPath::sm_uiWallBlockSize);
                m_oPosition.x = end.x;
                m_oPosition.z = end.y;
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(9);
                HideCursors();
                if (m_bUnkD4)
                {
                    m_bUnkD4 = false;
                    GetHUDState().SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C),
                                                     static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
                }
            }
            else
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
            }
        }
        else
        {
            ASimJPTerrain* terrain = AParkManager::GetTerrain();
            unsigned int x = static_cast<unsigned int>(m_oPosition.x);
            unsigned int z = static_cast<unsigned int>(m_oPosition.z);
            unsigned int flags = terrain->GetUIFlags(x, z);
            if (ASimJPTerrain::IsBuildingFlag(flags))
            {
                return true;
            }
            if (IsRoadFlag(flags) == true)
            {
                return true;
            }
            if (flags == ASimJPTerrain::s_uiFence)
            {
                // A wall can only start at a post of its own size
                AWallUnitNode* post = AParkManager::GetWallManager()->GetPost(x, z);
                bool otherSize = false;
                if (post)
                {
                    if (post->GetType() < 4)
                    {
                        if (m_eWallSize != 0)
                        {
                            otherSize = true;
                        }
                    }
                    else if (post->GetType() < 8)
                    {
                        if (m_eWallSize != 1)
                        {
                            otherSize = true;
                        }
                    }
                    else if (m_eWallSize != 2)
                    {
                        otherSize = true;
                    }
                    if (otherSize)
                    {
                        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
                        return true;
                    }
                }
            }
            GetStartPoint();
            m_oStartPosition = m_oPosition;
            m_bLaying = true;
        }
        return true;
    case 0x8C:
        m_bTargetMoved = true;
        GetStartPoint();
        m_bLaying = false;
        HideCursors();
        TransferControl(new ADemolishState(4, false));
        return true;
    case 0x72:
        m_bLaying = false;
        HideCursors();
        return true;
    case 0x48:
        if (m_pSelectedWall)
        {
            TransferControl(new AUnitMaintenanceState(0));
            HideCursors();
        }
        return true;
    case 0x7C:
        if (m_pSelectedWall)
        {
            AWallManager* wallManager = AParkManager::GetWallManager();
            AWallUnitNode* post = wallManager->GetPost(m_iTargetX, m_iTargetZ);
            if (post)
            {
                wallManager->FindWeakestWall(post, false);
                g_oTheApp.GetRootTask()->GetGUISystem();
                Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
                GetHUDState().SetHintMessage(locale->Get(0x1406), 0.0f);
                HideCursors();
            }
        }
        return true;
    case 0x87:
        TransferControl(new ATacMapState());
        return true;
    case 0x2B:
        RemoveSelf();
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
