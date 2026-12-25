// ABuildPlacementState: the state of placing a building.
#include "ABuildPlacementState.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "APlayerInfo.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ABuildPlacementState)

void ABuildPlacementState::MakeCursor()
{
}

void ABuildPlacementState::OnActivate()
{
    AScrollingState::OnActivate();
    m_unk114 = false;
    if (m_pPlacement->m_oUnitName.IsEmpty())
    {
        RemoveSelf();
    }
}

void ABuildPlacementState::RenderUIMeshes()
{
    RenderUIMesh(*m_pPlacement, false);
    if (&m_oPlacement == m_pPlacement)
    {
        RenderUIMesh(m_oGhostPlacement, true);
    }
}

void ABuildPlacementState::RotateThing(int direction)
{
    PlayTransitionSound(6);
    m_pPlacement->m_ucFacing = (m_pPlacement->m_ucFacing + direction + 4) & 3;
}

bool ABuildPlacementState::CanRotateThing()
{
    return m_pPlacement->m_bCanRotate;
}

void ABuildPlacementState::OnRemoval()
{
    AParkManager::GetPlayerInfo()->ClearMoneyPreview();
    AGameState::OnRemoval();
}

void ABuildPlacementState::CreateDecalArray()
{
    m_pPlacement->m_iNumDecals = m_pPlacement->m_iSizeX * m_pPlacement->m_iSizeZ + m_pPlacement->m_iNumExits;
    m_pPlacement->m_ppDecals = new Toshi::TTerrainDecal*[m_pPlacement->m_iNumDecals];
    for (int i = 0; i < m_pPlacement->m_iNumDecals; i++)
    {
        m_pPlacement->m_ppDecals[i] = 0;
    }
}
