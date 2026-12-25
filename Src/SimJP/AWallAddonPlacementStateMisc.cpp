// AWallAddonPlacementState: small functions.
#include "AStateClasses.h"
#include "AParkManager.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "AUnitBuilding.h"

AUnitBuilding* AWallAddonPlacementState::PlaceThing(bool& placed)
{
    Toshi::TVector3 position;
    PrePlaceBuilding(position);
    if (m_pWall)
    {
        AWallUnitNode* addon = AParkManager::GetWallManager()->ChangeWallIntoAddon(m_pWall, m_eAddonType, m_bFlipped, 0);
        PostPlaceBuilding(addon->GetAddonUnit(), position);
        placed = true;
        return addon->GetAddonUnit();
    }
    placed = false;
    return 0;
}

void AWallAddonPlacementState::RotateThing(int direction)
{
    m_bFlipped = !m_bFlipped;
    m_pPlacement->m_ucFacing = 0xFF;
}
