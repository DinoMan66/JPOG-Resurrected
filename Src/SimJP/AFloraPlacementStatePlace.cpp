// AFloraPlacementState: planting trees and taking them away.
#include "AFloraPlacementState.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ATreeManager.h"
#include "TMath.h"

bool AFloraPlacementState::PlaceFlora(AGUICommands::eSimJPCommandEnum command)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TMath::Clip(m_oPosition.x, 0.0f, static_cast<float>(terrain->GetHeightField()->GetFieldSizeX()));
    Toshi::TMath::Clip(m_oPosition.y, 0.0f, static_cast<float>(terrain->GetHeightField()->GetFieldSizeZ()));
    unsigned int x = static_cast<unsigned int>(m_oPosition.x);
    unsigned int z = static_cast<unsigned int>(m_oPosition.y);
    if (x >= terrain->GetHeightField()->GetFieldSizeX() || z >= terrain->GetHeightField()->GetFieldSizeZ())
    {
        return false;
    }
    Toshi::TVector3 position;
    position.x = m_oPosition.x;
    position.z = m_oPosition.y;
    terrain->GetHeight(position);
    unsigned int flags = terrain->GetUIFlags(x, z);
    switch (command)
    {
    case 0x8E:
        PlaceTrees(x, z, TREETYPE_PALEO);
        return true;
    case 0x8F:
        PlaceTrees(x, z, TREETYPE_MODERN);
        return true;
    case 0x91:
        if (flags == ASimJPTerrain::s_uiPaleoTree || flags == ASimJPTerrain::s_uiModernTree)
        {
            PlayTreeRemovalSound(position);
            for (unsigned int removeX = x - 8; removeX <= x + 8; removeX += 8)
            {
                if (removeX < terrain->GetHeightField()->GetFieldSizeX())
                {
                    for (unsigned int removeZ = z - 8; removeZ <= z + 8; removeZ += 8)
                    {
                        if (removeZ < terrain->GetHeightField()->GetFieldSizeZ() && terrain->IsTree(removeX, removeZ))
                        {
                            AParkManager::GetTreeManager()->RemoveTrees(removeX, removeZ);
                        }
                    }
                }
            }
            RefreshSteerManager(x, z);
        }
        return true;
    }
    return false;
}
