// AGatePlacementState: the commands of the context buttons.
#include "AStateClasses.h"
#include "AParkManager.h"
#include "AWallManager.h"

void AGatePlacementState::OnActivate()
{
    AScrollingState::OnActivate();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0x89), static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0));
}

bool AGatePlacementState::CanPlace(int x, int z, eWallDirEnum direction)
{
    AWallManager* wallManager = AParkManager::GetWallManager();
    AWallUnitNode* first = 0;
    AWallUnitNode* second = 0;
    wallManager->GetJoiningPosts(m_pSelectedWall, first, second);
    if (first && !CanGateBePlacedBesideThisPost(first))
    {
        return false;
    }
    if (second && !CanGateBePlacedBesideThisPost(second))
    {
        return false;
    }
    return true;
}
