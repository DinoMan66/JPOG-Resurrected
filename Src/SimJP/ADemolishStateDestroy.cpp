// ADemolishState::DestroySelection: tears down what is selected. Buildings and the addons of walls ask first.
// This file calls the assignment and the destructor of the strings out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"
#include "AApplication.h"
#include "AFloraPlacementState.h"
#include "AGameController.h"
#include "ALocale.h"
#include "AMessagePopupState.h"
#include "AParkManager.h"
#include "ARoadPoint.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "ASteerManager.h"
#include "ATarget.h"
#include "ATreeManager.h"
#include "AUnitBuilding.h"
#include "AUnitSelection.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// repeated: the button is still held down, so nothing is said when there is nothing to destroy
void ADemolishState::DestroySelection(bool repeated)
{
    bool deselect = true;
    if (m_uiSelectedType == ASimJPTerrain::s_uiWater || m_uiSelectedType == 0)
    {
        if (!repeated)
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        }
        return;
    }
    AUnitSelection* unitSelection = AParkManager::GetUnitSelection();
    if (m_uiSelectedType == ASimJPTerrain::s_uiRoad && (m_uiSelectFlags & 8))
    {
        if (m_pSelectedRoad)
        {
            m_pSelectedRoad->SetSelectionNone();
        }
        AParkManager* parkManager = AParkManager::GetParkManager();
        unsigned int x = m_unk78 << ASimJPTerrain::s_uiTerrainUIShift;
        unsigned int z = m_unk7C << ASimJPTerrain::s_uiTerrainUIShift;
        parkManager->ClearUIFlags(x, z, x + 1, z + 1, 0xFFFFFFFF);
        m_pSelectedRoad = 0;
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(10);
    }
    else if ((m_uiSelectedType == ASimJPTerrain::s_uiPaleoTree || m_uiSelectedType == ASimJPTerrain::s_uiModernTree) && (m_uiSelectFlags & 2))
    {
        unsigned int x = m_unk78 << ASimJPTerrain::s_uiTerrainUIShift;
        unsigned int z = m_unk7C << ASimJPTerrain::s_uiTerrainUIShift;
        AParkManager::GetTreeManager()->ApplyAnimation(x, z, static_cast<ATreeManager::TREEANIMATIONTYPE>(2), -1.0f, Toshi::TVector3::VEC_ZERO,
                                                       Toshi::TVector3::VEC_POSZ, 0.0f);
        ASteerManager::GetSteerManager()->UpdatePathfinding(x - 4, z - 4, x + 4, z + 4, false);
        AFloraPlacementState::PlayTreeRemovalSound(g_oTheApp.GetRootTask()->GetGameController()->GetTarget()->GetTargettedTerrain());
    }
    else if ((m_uiSelectedType == ASimJPTerrain::s_uiBuilding || m_uiSelectedType == ASimJPTerrain::s_uiFreeBuilding ||
              m_uiSelectedType >= ASimJPTerrain::s_uiFreeBuildingHighRectBL) && (m_uiSelectFlags & 1))
    {
        m_uiSelectedType = ASimJPTerrain::s_uiBuilding;
        if (!unitSelection->GetSelectedUnit() || !unitSelection->GetSelectedUnit()->IsA(AUnitBuilding::m_sClass))
        {
            if (!repeated)
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
            }
            deselect = false;
        }
        else
        {
            AUnitBuilding* building = static_cast<AUnitBuilding*>(unitSelection->GetSelectedUnit());
            building->GetSteer().GetPosition();
            if (building->IsBuildingOnFence())
            {
                return;
            }
            Toshi::TLString title;
            Toshi::TLString text;
            m_pBuilding = building;
            title = ALocale::FormatTags(0x1061, building->GetScreenName());
            text = ALocale::FormatTags(0x1062, building->GetScreenName());
            Toshi::TSystem::GetLocale();
            AMessagePopupState* popup = new AMessagePopupState(
                title, text, true, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
            sm_oPopupListener.Connect(&popup->m_oResponseEmitter, this, OnDemolishBuilding, 0);
            g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
            deselect = false;
        }
    }
    else if (m_uiSelectedType == ASimJPTerrain::s_uiFence && (m_uiSelectFlags & 4))
    {
        if (HasValidSelectedWall())
        {
            AUnitBuilding* addon = GetSelectedWallAddon();
            if (addon)
            {
                Toshi::TLString title;
                Toshi::TLString text;
                m_pBuilding = addon;
                title = ALocale::FormatTags(0x1061, m_pBuilding->GetScreenName());
                text = ALocale::FormatTags(0x1062, m_pBuilding->GetScreenName());
                Toshi::TSystem::GetLocale();
                AMessagePopupState* popup = new AMessagePopupState(
                    title, text, true, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                    static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
                sm_oPopupListener.Connect(&popup->m_oResponseEmitter, this, OnDemolishWallAddon, 0);
                g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
                deselect = false;
            }
            else
            {
                DestroySelectedWallRegion();
            }
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
            deselect = false;
        }
    }
    if (deselect)
    {
        DeinitializeSelection();
    }
}
