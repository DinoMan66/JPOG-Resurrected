// ACleanerControllerList (SimJP.exe)
#include "AParkManager.h"
#include "AUnitStaff.h"
#include "AActualStaffController.h"
#include "AUnitManager.h"
#include "AServiceTarget.h"
#include "ASteer.h"
#include "AUnitBuilding.h"

void __stdcall ACleanerControllerList::InitialiseStatic()
{
}

void __stdcall ACleanerControllerList::DeinitialiseStatic()
{
}

ACleanerControllerList::ACleanerControllerList()
    : AActualStaffControllerList(10, true)
{
}

ACleanerControllerList::~ACleanerControllerList()
{
}

bool ACleanerControllerList::AssignStaffTask(AUnit& unit, AServiceTarget* target)
{
    ASteer& steer = unit.GetSteer();
    if (target)
    {
        AUnit* building = target->GetUnit();
        if (building && steer.Command_SetTargetBuilding(*static_cast<AUnitBuilding*>(building), static_cast<AInteriorNetworkNames::NetworkTypes>(4)))
        {
            return true;
        }
    }
    return false;
}

AUnit* ACleanerControllerList::CreateNewStaffAux(AActualStaffController* controller)
{
    AUnitBuilding* building = static_cast<AUnitBuilding*>(controller->GetOwner());
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    AUnitStaff* cleaner = static_cast<AUnitStaff*>(unitManager->CreateUnit("cleaner", building->GetSteer().GetPosition(), Toshi::TVector3::VEC_POSX));
    cleaner->SetDepot(building);
    building->UnitEnterBuildingNetwork(*cleaner, static_cast<AInteriorNetworkNames::NetworkTypes>(2), 0);
    return cleaner;
}
