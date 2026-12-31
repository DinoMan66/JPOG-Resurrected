// ADefaultState: the commands of the state in which nothing is being built.
#include "ADefaultState.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "AStartMenuState.h"
#include "ATacMapState.h"
#include "AUnit.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitInfoState.h"
#include "AUnitSelection.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

bool ADefaultState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_bShowHUDAfterwards = true;
    switch (command)
    {
    case 0x30:
        guiSystem->SetHUDVisible(!guiSystem->IsHUDVisible());
        guiSystem->UpdateHUDComponents();
        return true;
    case 0xB:
        // Only a click into the park, not one on a window
        if (AGUISystem::GetGUISystem()->GetScreen()->GetWidgetUnderPointer() == AGUISystem::GetGUISystem()->GetScreen())
        {
            AUnitSelection* selection = AParkManager::GetUnitSelection();
            if (!m_oPreviousUnit || !m_oPreviousUnit->m_pUnit)
            {
                if (selection->GetSelectedUnit())
                {
                    selection->SetSelectedUnit(0);
                    UpdateSelectedUnit();
                    ACameraManager::GetCameraManager()->SetCameraType(m_pWorldCameraClass);
                }
                break;
            }
            AUnit* unit = m_oPreviousUnit->m_pUnit;
            if (unit->IsA(AUnitBuilding::m_sClass) && !unit->IsWall())
            {
                TransferControl(new AUnitInfoState(m_oPreviousUnit));
            }
            else
            {
                selection->SetSelectedUnit(m_oPreviousUnit->m_pUnit);
                m_oPreviousUnit->m_pUnit->GetTypeInfo()->m_bBeenSelected = true;
                UpdateSelectedUnit();
                ACameraManager::GetCameraManager()->SetCameraType(m_pFollowCameraClass);
            }
            return true;
        }
        break;
    case 0x1B:
    {
        AUnitSelection* selection = AParkManager::GetUnitSelection();
        selection->SelectNextUnitSameType();
        selection->GetSelectedUnit(m_oSelectedUnit);
        UpdateSelectedUnit();
        return true;
    }
    case 0x1C:
    {
        AUnitSelection* selection = AParkManager::GetUnitSelection();
        selection->SelectPrevUnitSameType();
        selection->GetSelectedUnit(m_oSelectedUnit);
        UpdateSelectedUnit();
        return true;
    }
    case 0x87:
        TransferControl(new ATacMapState);
        return true;
    case 4:
    case 5:
    case 6:
    case 0x2C:
    {
        guiSystem->SetHUDVisible(true);
        AUnitSelection* selection = AParkManager::GetUnitSelection();
        if (selection->GetSelectedUnit())
        {
            selection->SetSelectedUnit(0);
            UpdateSelectedUnit();
            ACameraManager::GetCameraManager()->SetCameraType(m_pWorldCameraClass);
        }
        else
        {
            TransferControl(new AStartMenuState);
        }
        return true;
    }
    }
    return AGameState::ProcessCommand(command, widget);
}
