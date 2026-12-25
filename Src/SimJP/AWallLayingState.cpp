// AWallLayingState: the state in which the player lays walls and fences.
#include "AWallLayingState.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "AInstanceNode.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ASafariNetworkManager.h"
#include "AWallManager.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AWallLayingState)

void AWallLayingState::DrawCost(int x, int y)
{
}

void AWallLayingState::GetCurSelectedAddonNode()
{
}

void AWallLayingState::Render()
{
}

void AWallLayingState::OnRemoval()
{
    AGameState::OnRemoval();
}

void AWallLayingState::OnInsertion()
{
    AGameState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    ACameraManager::GetCameraManager()->GetActiveCamera()->GotoMaxHeight();
    AParkManager::GetSafariNetworkManager()->RefreshTerrainFlags();
}

void AWallLayingState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
    AParkManager::GetPlayerInfo()->ClearMoneyPreview();
}

void AWallLayingState::DestroyWall()
{
    static AWallManager* wallManager = AParkManager::GetWallManager();
    GetCurSelectedWallNode();
    if (m_pSelectedWall)
    {
        wallManager->DestroyWall(m_pSelectedWall, true, false);
        m_pSelectedWall = 0;
    }
}

void AWallLayingState::OnActivate()
{
    AScrollingState::OnActivate();
    m_bTargetMoved = true;
    m_iTargetX = -1;
    m_iTargetZ = -1;
    if (AParkManager::GetWallManager()->GetWallCount() == 0)
    {
        m_bUnkD4 = true;
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
    }
    else
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
    }
    AParkManager::GetPlayerInfo()->SetMoneyPreview(0, static_cast<APlayerInfo::MoneyType>(8), m_oCostText);
}

void AWallLayingState::SetAllLightingNodes(Toshi::TNodeList<ACursorNode>& nodes, Toshi::TResource* lightingNode)
{
    for (Toshi::TNodeList<ACursorNode>::Iterator it = nodes.Begin(); it != Toshi::TNodeList<ACursorNode>::Iterator(nodes.End()); ++it)
    {
        it->m_pObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetTransformObject()->SetParent(lightingNode);
    }
}

void AWallLayingState::UpdateStatus()
{
    APlayerInfo* playerInfo = AParkManager::GetPlayerInfo();
    if (!m_bWallVisible)
    {
        m_iCost = 0;
        m_bCanAfford = true;
        m_bTooManyWalls = false;
        playerInfo->SetMoneyPreview(0, static_cast<APlayerInfo::MoneyType>(8), m_oCostText);
    }
    else
    {
        CalcCosts(false);
        m_bCanAfford = playerInfo->SetMoneyPreview(m_iCost, static_cast<APlayerInfo::MoneyType>(8), m_oCostText);
        AWallManager* wallManager = AParkManager::GetWallManager();
        m_bTooManyWalls = wallManager->GetWallCount() + m_iNumNewWalls > wallManager->GetNumWallsAllowed();
    }
}

void AWallLayingState::HideCursors()
{
    for (Toshi::TNodeList<ACursorNode>::Iterator first = m_oUsedCursors1.Begin(); first != Toshi::TNodeList<ACursorNode>::Iterator(m_oUsedCursors1.End()); ++first)
    {
        first->m_pObject->SetVisible(false);
        first->m_pObject->SetRender(false, true);
    }
    for (Toshi::TNodeList<ACursorNode>::Iterator second = m_oUsedCursors2.Begin(); second != Toshi::TNodeList<ACursorNode>::Iterator(m_oUsedCursors2.End()); ++second)
    {
        second->m_pObject->SetVisible(false);
        second->m_pObject->SetRender(false, true);
    }
    for (Toshi::TNodeList<ACursorNode>::Iterator third = m_oUsedCursors3.Begin(); third != Toshi::TNodeList<ACursorNode>::Iterator(m_oUsedCursors3.End()); ++third)
    {
        third->m_pObject->SetVisible(false);
        third->m_pObject->SetRender(false, true);
    }
    m_oFreeCursors1.Append(m_oUsedCursors1);
    m_oFreeCursors2.Append(m_oUsedCursors2);
    m_oFreeCursors3.Append(m_oUsedCursors3);
}
