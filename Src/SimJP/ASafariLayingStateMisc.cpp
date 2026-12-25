// ASafariLayingState: gates in the walls and the hint of the state.
#include "ASafariLayingState.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ARegisteredClasses.h"
#include "AParkManager.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "ASafariNetwork.h"
#include "ASafariPath.h"

AWallUnitNode* ASafariLayingState::WallToGate(AWallUnitNode* wall)
{
    AWallUnitNode* gate = AParkManager::GetWallManager()->ChangeWallIntoAddon(wall, static_cast<AWallManager::WALLADDON_TYPE>(0), false, 0);
    AParkManager::GetBuildingAnimSys()->AddBuilding(gate->m_pAddonUnit, static_cast<ABuildingAnimationSystem::BUILDINGANIM>(0));
    return gate;
}

float ASafariLayingState::ComputePathLength()
{
    return m_pNetwork->GetPathLengthInMeters() + m_oPath.GetLengthInMeters();
}
