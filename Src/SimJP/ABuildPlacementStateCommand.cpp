// ABuildPlacementState: the commands while a building is placed.
#include "ABuildPlacementState.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "ATacMapState.h"
#include "AUnitBuilding.h"
#include "AVibrationManager.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TVector.h"

bool ABuildPlacementState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    switch (command)
    {
    case 0x71:      // place it here
        if (!m_pPlacement->m_iBlocked)
        {
            CalculateBlockFlags();
        }
        if (!m_pPlacement->m_iBlocked)
        {
            bool placed;
            AUnitBuilding* building = PlaceThing(placed);
            if (building)
            {
                AVibrationManager* vibrationManager = AVibrationManager::ms_pVibrationManager;
                Toshi::TVector3 position;
                building->GetSteer().GetPosition(position);
                float radius = Toshi::TMath::Max(building->GetHalfFootPrint().x, building->GetHalfFootPrint().y) * 4.0f;
                vibrationManager->AddVibration(Toshi::TVector4(position.x, position.y, position.z, 1.0f), 128.0f, 1.0f, radius,
                                               radius * 2.0f, 2);
            }
            if (placed)
            {
                if (building && building->HasPostCreatedGameState())
                {
                    building->SwitchToPostCreatedGameState();
                }
                else if (!DoRemoveState())
                {
                    // The next one must not stand on the one just placed
                    m_pPlacement->m_iBlocked = 1;
                    m_unk130 = 2.0f;
                }
                else
                {
                    RemoveSelf();
                }
            }
            else
            {
                m_unk130 = 2.0f;
            }
        }
        else
        {
            ASoundManager::GetInstance()->PlaySound(11);
        }
        return true;
    case 0x1C:
        RotateThing(1);
        return true;
    case 0x1B:
        RotateThing(-1);
        return true;
    case 0x89:
        RotateThing(1);
        return true;
    case 0x87:
        TransferControl(new ATacMapState());
        return true;
    case 4:
        if (m_pPlacement == &m_oPlacement)
        {
            // The first of two linked buildings has been chosen: give its ground free again
            terrain->ClearRegion(m_oGhostPlacement.m_iMinX << ASimJPTerrain::s_uiTerrainUIShift,
                                 m_oGhostPlacement.m_iMinZ << ASimJPTerrain::s_uiTerrainUIShift,
                                 m_oGhostPlacement.m_iMaxX << ASimJPTerrain::s_uiTerrainUIShift,
                                 m_oGhostPlacement.m_iMaxZ << ASimJPTerrain::s_uiTerrainUIShift);
        }
        // fall through
    case 0x2B:
        RemoveSelf();
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
