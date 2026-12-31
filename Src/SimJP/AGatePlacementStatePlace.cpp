// AGatePlacementState: placing the gate.
#include "AStateClasses.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ATarget.h"
#include "AUnitFactoryUnitType.h"
#include "AWallManager.h"
#include "TMath.h"

extern AApplication g_oTheApp;

AGatePlacementState::AGatePlacementState(AWallManager::WALLADDON_TYPE type)
    : m_eAddonType(type),
      m_oUnk70(Toshi::TVector3::VEC_POSX),
      m_pSelectedWall(0),
      m_bFlipped(false),
      m_unkBD(false),
      m_ppRoadDecals(0)
{
    m_iSquareX = -1;
    m_iSquareZ = -1;
    switch (m_eAddonType)
    {
    case 3:
        m_uiNumDecals = 1;
        break;
    default:
        m_uiNumDecals = 2;
        break;
    }
    m_ppDecals = new Toshi::TTerrainDecal*[m_uiNumDecals];
    m_pRoadPoints = new Toshi::TVector2[m_uiNumDecals];
    for (unsigned int i = 0; i < m_uiNumDecals; i++)
    {
        m_ppDecals[i] = 0;
    }
    m_uiNumRoadDecals = 40;
    m_ppRoadDecals = new Toshi::TTerrainDecal*[m_uiNumRoadDecals];
    for (unsigned int j = 0; j < m_uiNumRoadDecals; j++)
    {
        m_ppRoadDecals[j] = 0;
    }
}

AGatePlacementState::~AGatePlacementState()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    for (unsigned int i = 0; i < m_uiNumDecals; i++)
    {
        terrain->DestroyDecal(m_ppDecals[i]);
        m_ppDecals[i] = 0;
    }
    for (unsigned int j = 0; j < m_uiNumRoadDecals; j++)
    {
        terrain->DestroyDecal(m_ppRoadDecals[j]);
        m_ppRoadDecals[j] = 0;
    }
    delete[] m_ppDecals;
    if (m_pRoadPoints)
    {
        delete[] m_pRoadPoints;
    }
    delete[] m_ppRoadDecals;
}

bool AGatePlacementState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 3:
        if (m_pSelectedWall != 0 && m_bCanPlace == true)
        {
            Toshi::TVector3 position = g_oTheApp.GetRootTask()->GetGameController()->GetTarget()->GetTargettedTerrain();
            PlaceGate(position);
            RemoveSelf();
        }
        return true;
    case 0x89:
        m_bFlipped = !m_bFlipped;
        switch (m_eAddonType)
        {
        case AWallManager::WALLADDON_VENT:
            MakeViewingVentRoadPointCursors();
            break;
        case AWallManager::WALLADDON_SAFARI:
            MakeSafariDepotRoadPointCursors();
            break;
        }
        m_oDirection.RotateY(Toshi::TMath::PI);
        CreatePlacementCursor(m_oPosition, m_oDirection, m_unkBD);
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}

void AGatePlacementState::PlaceGate(Toshi::TVector3& position)
{
    AWallManager* walls = AParkManager::GetWallManager();
    int cost = 0;
    walls->GetTypeInfoForAddon(m_eAddonType)->GetUnitAttribute(cost, "Traits", "BuildCost");
    if (cost > 0)
    {
        if (cost > AParkManager::GetPlayerInfo()->GetPlayerMoney())
        {
            return;
        }
        AParkManager::GetPlayerInfo()->HaveCost(cost, static_cast<APlayerInfo::MoneyType>(8));
    }
    walls->ChangeWallIntoAddon(m_pSelectedWall, m_eAddonType, m_bFlipped, 0);
}
