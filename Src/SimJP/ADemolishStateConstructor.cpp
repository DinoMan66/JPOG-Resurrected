// ADemolishState: its constructor.
#include "AStateClasses.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "AWallBlockPath.h"
#include "TNewDelete.h"
#include "TSystem.h"

ADemolishState::ADemolishState(unsigned int selectFlags, bool maxHeight)
    : m_uiSelectFlags(selectFlags), m_unk80(0), m_unk84(0), m_bButtonReleased(true),
      m_unkA4(Toshi::TSystem::GetCStringPool()->Get("wt1pst")), m_unkA8(Toshi::TSystem::GetCStringPool()->Get("wt2pst")),
      m_unkAC(Toshi::TSystem::GetCStringPool()->Get("wt3pst")), m_strTraits(Toshi::TSystem::GetCStringPool()->Get("Traits")),
      m_strBuildCost(Toshi::TSystem::GetCStringPool()->Get("BuildCost")), m_strTraits2(Toshi::TSystem::GetCStringPool()->Get("Traits"))
{
    for (int i = 0; i < 4; i++)
    {
        m_apSelectedWalls[i] = 0;
    }
    m_pSelectedRoad = 0;
    m_uiFieldSizeX = AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX();
    m_uiFieldSizeZ = AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ();
    m_uiSelectedType = 0;
    m_unk7C = 0;
    m_unk78 = 0;
    m_iWallBlockSize = AWallBlockPath::sm_uiWallBlockSize;
    m_iNumSelectedWalls = m_iWallBlockSize >> 3;
    if (maxHeight)
    {
        ACameraManager::GetCameraManager()->GetActiveCamera()->GotoMaxHeight();
    }
}
