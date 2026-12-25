// ADemolishState: the selected buildings, roads and walls.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"
#include "ATacMapState.h"
#include "ASimJPTerrain.h"
#include "ATerrainSelection.h"
#include "ATreeManager.h"
#include "AParkManager.h"
#include "AUnitManager.h"
#include "AUnitSelection.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "ARoadPoint.h"
#include "ASafariNetworkManager.h"
#include "AUnitBuilding.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"
#include "ASoundManager.h"
#include "TMemory.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool ADemolishState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x2B:
        RemoveSelf();
        return true;
    case 0x87:
        TransferControl(new ATacMapState());
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}

void ADemolishState::OnInsertion()
{
    AGameState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    if (m_uiSelectFlags & 0x10)
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8B),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
    else
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
}

void ADemolishState::OnRemoval()
{
    DeinitializeSelection();
    AParkManager::GetTerrainSelection()->Activate(false);
    AGameState::OnRemoval();
    Toshi::TTerrainDecal::ClearPolyFreeList();
    AParkManager::GetSafariNetworkManager()->RefreshTerrainFlags();
}

bool __stdcall ADemolishState::OnDemolishBuilding(ADemolishState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        state->DemolishBuildingRefund(state->m_pBuilding);
        AUnitManager::GetUnitManager()->DestroyUnit(state->m_pBuilding);
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(5);
        state->DeinitializeSelection();
    }
    state->m_pBuilding = 0;
    return false;
}

void ADemolishState::DeinitializeSelection()
{
    if (m_uiSelectedType == ASimJPTerrain::s_uiWater || m_uiSelectedType == 0)
    {
        return;
    }
    AUnitSelection* unitSelection = AParkManager::GetUnitSelection();
    if (ASimJPTerrain::IsUIFlagRoad(m_uiSelectedType))
    {
        if (m_pSelectedRoad)
        {
            m_pSelectedRoad->SetSelectionNone();
            m_pSelectedRoad = 0;
        }
    }
    else if (ASimJPTerrain::IsUIFlagATree(m_uiSelectedType))
    {
        AParkManager::GetTreeManager()->ResetInvalidColour();
    }
    else if (m_uiSelectedType == ASimJPTerrain::s_uiBuilding || m_uiSelectedType == ASimJPTerrain::s_uiFreeBuilding ||
             m_uiSelectedType >= ASimJPTerrain::s_uiFreeBuildingHighRectBL)
    {
        AUnit* unit = unitSelection->GetSelectedUnit();
        if (unit && unit->IsBuilding() == true)
        {
            static_cast<AUnitBuilding*>(unit)->SetLightingNode(g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(0));
        }
        unitSelection->SetSelectedUnit(0);
        unitSelection->SetSelectionType(static_cast<AUnitSelection::UnitSelectionType>(0));
    }
    else if (m_uiSelectedType == ASimJPTerrain::s_uiFence)
    {
        unitSelection->SetSelectedUnit(0);
        unitSelection->SetSelectionType(static_cast<AUnitSelection::UnitSelectionType>(0));
        AWallManager* wallManager = AParkManager::GetWallManager();
        for (int i = 0; i < m_iNumSelectedWalls; i++)
        {
            wallManager->SetSelectedWall(0, i);
            m_apSelectedWalls[i] = 0;
        }
    }
}

AUnitBuilding* ADemolishState::GetSelectedWallAddon()
{
    for (int i = 0; i < m_iNumSelectedWalls; i++)
    {
        if (m_apSelectedWalls[i] && m_apSelectedWalls[i]->IsAddon() == true)
        {
            return m_apSelectedWalls[i]->GetAddonUnit();
        }
    }
    return 0;
}

bool __stdcall ADemolishState::OnDemolishWallAddon(ADemolishState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        state->DestroySelectedWallRegion();
        state->DeinitializeSelection();
    }
    state->m_pBuilding = 0;
    return false;
}
