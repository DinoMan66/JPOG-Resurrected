// AWallLayingState: small functions.
#include "AWallLayingState.h"
#include "AParkManager.h"
#include "AWallManager.h"
#include "AGameController.h"
#include "ATarget.h"
#include "ASimJPTerrain.h"
#include "AUnitSelection.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AWallLayingState::GetCurSelectedWallNode()
{
    AWallManager* wallManager = AParkManager::GetWallManager();
    m_oTarget = g_oTheApp.GetRootTask()->GetGameController()->GetTarget()->GetTargettedTerrain();
    int blockX = static_cast<int>(m_oTarget.x) & ~7;
    int blockZ = static_cast<int>(m_oTarget.z) & ~7;
    int x = blockX + 4;
    int z = blockZ + 4;
    if (x >= static_cast<int>(AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX()) || z >= static_cast<int>(AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ()))
    {
        m_bTargetMoved = false;
        return;
    }
    if (x == m_iTargetX && z == m_iTargetZ)
    {
        m_bTargetMoved = false;
        return;
    }
    m_bTargetMoved = true;
    m_iTargetX = x;
    m_iTargetZ = z;
    m_pSelectedWall = wallManager->GetWall(blockX + 6, z, static_cast<eWallDirEnum>(0), true);
    if (!m_pSelectedWall)
    {
        m_pSelectedWall = wallManager->GetWall(m_iTargetX + 2, m_iTargetZ + 2, static_cast<eWallDirEnum>(0), true);
        if (!m_pSelectedWall)
        {
            m_pSelectedWall = wallManager->GetWall(m_iTargetX, m_iTargetZ + 2, static_cast<eWallDirEnum>(0), true);
            if (!m_pSelectedWall)
            {
                AWallUnitNode* wall = wallManager->GetWall(m_iTargetX - 2, m_iTargetZ + 2, static_cast<eWallDirEnum>(0), true);
                if (wall)
                {
                    m_pSelectedWall = wall;
                }
                else
                {
                    m_pSelectedWall = 0;
                }
            }
        }
    }
    if (m_pSelectedWall && !m_bLaying)
    {
        AParkManager::GetUnitSelection()->SetSelectionType(static_cast<AUnitSelection::UnitSelectionType>(2));
    }
    else
    {
        AParkManager::GetUnitSelection()->SetSelectionType(static_cast<AUnitSelection::UnitSelectionType>(0));
    }
}
