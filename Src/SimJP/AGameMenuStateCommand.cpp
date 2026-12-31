// AGameMenuState::DoMenuCommand: what the items of the game menu do.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AWeatherManager.h"
#include "AGameMenuState.h"
#include "AArtifactPlacementState.h"
#include "ABuildPlacementState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "ADinopediaState.h"
#include "AFloraPlacementState.h"
#include "AGUIMenuItem.h"
#include "AHeadOfficeDialogState.h"
#include "AParkManager.h"
#include "APathLayingState.h"
#include "ARoadAddonPlacementState.h"
#include "ASelectState.h"
#include "AStateClasses.h"
#include "ATerraformPreset.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitInfoState.h"
#include "AUnitManager.h"
#include "AWallLayingState.h"
#include "AWallManager.h"
#include "TNewDelete.h"
#include "TSystem.h"

void AGameMenuState::DoMenuCommand(AGUIMenuItem* item)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString roadCommand = pool->Get("road");
    static Toshi::TPCString binCommand = pool->Get("bin");
    static Toshi::TPCString benchCommand = pool->Get("bench");
    static Toshi::TPCString lakeCommand = pool->Get("Lake");
    static Toshi::TPCString mountainCommand = pool->Get("Mountain");
    static Toshi::TPCString hillCommand = pool->Get("Hill");
    static Toshi::TPCString flattenCommand = pool->Get("Flatten");
    static Toshi::TPCString freeformCommand = pool->Get("Freeform");
    static Toshi::TPCString modernFloraCommand = pool->Get("ModernFlora");
    static Toshi::TPCString paleoFloraCommand = pool->Get("PaleoFlora");
    static Toshi::TPCString demolishCommand = pool->Get("Demolish");
    static Toshi::TPCString carnivoreLureCommand = pool->Get("lurecrn");
    static Toshi::TPCString herbivoreLureCommand = pool->Get("lurehrb");
    static Toshi::TPCString dinopediaCommand = pool->Get("Dinopedia");
    static Toshi::TPCString emergencyOnCommand = pool->Get("EmergencyOn");
    static Toshi::TPCString emergencyOffCommand = pool->Get("EmergencyOff");
    static Toshi::TPCString buildParkEntranceCommand = pool->Get("BuildParkEntrance");
    static Toshi::TPCString gotoParkEntranceCommand = pool->Get("GotoParkEntrance");
    static Toshi::TPCString gotoChopperCommand = pool->Get("GotoChopper");
    static Toshi::TPCString gotoSafariCommand = pool->Get("GotoSafari");
    static Toshi::TPCString objectivesCommand = pool->Get("AHeadOfficeObjectivesDialog");
    Toshi::TPCString command = item->GetCommand();
    AWallManager* wallManager = AParkManager::GetWallManager();
    if (command == dinopediaCommand)
    {
        TransferControl(new ADinopediaState);
    }
    else if (command == emergencyOnCommand)
    {
        ToggleEmergencyMode();
    }
    else if (command == emergencyOffCommand)
    {
        ToggleEmergencyMode();
    }
    else if (command == gotoParkEntranceCommand)
    {
        AUnitManager* unitManager = AUnitManager::GetUnitManager();
        const Toshi::TVector3& position = ACameraManager::GetCameraManager()->GetActiveCamera()->GetPosition();
        AUnit* unit = unitManager->FindClosestUnitOfType(unitManager->GetUnitType("welccntr"), position);
        if (unit)
        {
            Toshi::TManagedPtr<AUnitProxy> proxy = unit->m_oProxy;
            m_pParent->TransferControl(new AUnitInfoState(proxy));
        }
        else
        {
            RemoveSelf();
        }
    }
    else if (command == gotoChopperCommand)
    {
        AUnitManager* unitManager = AUnitManager::GetUnitManager();
        const Toshi::TVector3& position = ACameraManager::GetCameraManager()->GetActiveCamera()->GetPosition();
        AUnit* unit = unitManager->FindClosestUnitOfType(unitManager->GetUnitType("rgrcopt"), position);
        if (unit)
        {
            Toshi::TManagedPtr<AUnitProxy> proxy = unit->m_oProxy;
            m_pParent->TransferControl(new ASelectState(proxy));
        }
        else
        {
            RemoveSelf();
        }
    }
    else if (command == gotoSafariCommand)
    {
        AUnitManager* unitManager = AUnitManager::GetUnitManager();
        const Toshi::TVector3& position = ACameraManager::GetCameraManager()->GetActiveCamera()->GetPosition();
        AUnit* unit = unitManager->FindClosestUnitOfType(unitManager->GetUnitType("jeep"), position);
        if (unit)
        {
            Toshi::TManagedPtr<AUnitProxy> proxy = unit->m_oProxy;
            m_pParent->TransferControl(new ASelectState(proxy));
        }
        else
        {
            RemoveSelf();
        }
    }
    else if (command == buildParkEntranceCommand)
    {
        m_pParent->TransferControl(new ABuildPlacementState("welccntr"));
    }
    else if (command == roadCommand)
    {
        m_pParent->TransferControl(new APathLayingState(0));
    }
    else if (command == binCommand || command == benchCommand)
    {
        m_pParent->TransferControl(new ARoadAddonPlacementState(command.GetCString().GetString(0)));
    }
    else
    {
        AWallManager::WALLADDON_TYPE addonType = wallManager->GetWallAddonType(command);
        if (addonType != 4)
        {
            m_pParent->TransferControl(new AWallAddonPlacementState(addonType, command.GetCString().GetString(0)));
        }
        else
        {
            AWallManager::WALLSIZE wallSize = wallManager->GetWallSectionSize(command);
            if (wallSize != 3)
            {
                m_pParent->TransferControl(new AWallLayingState(wallSize, 0));
            }
            else if (command == carnivoreLureCommand)
            {
                m_pParent->TransferControl(new AArtifactPlacementState(1));
            }
            else if (command == herbivoreLureCommand)
            {
                m_pParent->TransferControl(new AArtifactPlacementState(0));
            }
            else if (item->GetType() != 3)
            {
                if (command == lakeCommand)
                {
                    m_pParent->TransferControl(new ATerraformPreset(ATerraformPreset::TERRAFORM_LAKE));
                }
                else if (command == mountainCommand)
                {
                    m_pParent->TransferControl(new ATerraformPreset(ATerraformPreset::TERRAFORM_MOUNTAIN));
                }
                else if (command == hillCommand)
                {
                    m_pParent->TransferControl(new ATerraformPreset(ATerraformPreset::TERRAFORM_HILL));
                }
                else if (command == flattenCommand)
                {
                    m_pParent->TransferControl(new ATerraformPreset(ATerraformPreset::TERRAFORM_FLATTEN));
                }
                else if (command != freeformCommand)      // the tool for free terraforming is not in the released game
                {
                    if (command == modernFloraCommand)
                    {
                        m_pParent->TransferControl(new AFloraPlacementState(false));
                    }
                    else if (command == paleoFloraCommand)
                    {
                        m_pParent->TransferControl(new AFloraPlacementState(true));
                    }
                    else if (command == demolishCommand)
                    {
                        m_pParent->TransferControl(new ADemolishState(0xF, true));
                    }
                    else if (command == objectivesCommand)
                    {
                        TransferControl(new AHeadOfficeDialogState("AHeadOfficeObjectivesDialog"));
                    }
                    else if (item->GetType() != 1)
                    {
                        RemoveSelf();
                    }
                    else
                    {
                        TransferControl(new AParkManagerDialogState(command.GetCString().GetString(0)));
                    }
                }
            }
            else
            {
                m_pParent->TransferControl(new ABuildPlacementState(command.GetCString().GetString(0)));
            }
        }
    }
}
