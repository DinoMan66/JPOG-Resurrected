// ATerrainSelection: the area of terrain the player is pointing at.
#include "ATerrainSelection.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ATerrainSelection)

const Toshi::TVector2& ATerrainSelection::GetCenter()
{
    return m_oCenter;
}

bool ATerrainSelection::IsSquareSelection()
{
    return m_eSelectionType == TERRAIN_SELECT_SQUARE;
}

bool ATerrainSelection::IsCircleSelection()
{
    return m_eSelectionType == TERRAIN_SELECT_CIRCLE;
}

void ATerrainSelection::SetSelectionType(eTerrainSelectTypeEnum type)
{
    m_eSelectionType = type;
}

void ATerrainSelection::SetSelectionType(eTerrainSelectTypeEnum type, const Toshi::TVector2& center, unsigned int width, unsigned int height)
{
    m_eSelectionType = type;
    m_oCenter = center;
    m_uiWidth = width;
    m_uiHeight = height;
    BuildCursor();
}

void ATerrainSelection::SetSquareSelection(const Toshi::TVector2& center, unsigned int width, unsigned int height)
{
    m_eSelectionType = TERRAIN_SELECT_SQUARE;
    m_oCenter = center;
    m_uiWidth = width;
    m_uiHeight = height;
    BuildCursor();
}

void ATerrainSelection::ClearTerraformObstructions()
{
    m_uiNumTerraformObstructions = 0;
}

unsigned int ATerrainSelection::GetHeight()
{
    return m_uiHeight;
}

unsigned int ATerrainSelection::GetWidth()
{
    return m_uiWidth;
}

void ATerrainSelection::ClearFlags(unsigned char flags)
{
    m_ucFlags &= ~flags;
}

void ATerrainSelection::SetFlags(unsigned char flags)
{
    m_ucFlags |= flags;
}

void ATerrainSelection::SetPathSelection(const Toshi::TVector2& start, Toshi::TVector2& end)
{
    BuildCursor();
}

void ATerrainSelection::SetHeight(unsigned int height)
{
    m_uiHeight = height;
    BuildCursor();
}

void ATerrainSelection::SetWidth(unsigned int width)
{
    m_uiWidth = width;
    BuildCursor();
}

void ATerrainSelection::SetCenter(Toshi::TVector2 const& center)
{
    m_oCenter = center;
    BuildCursor();
}

void ATerrainSelection::SetSquareSelection(unsigned int width, unsigned int height)
{
    m_eSelectionType = (eTerrainSelectTypeEnum)0;
    m_uiWidth = width;
    m_uiHeight = height;
    BuildCursor();
}

bool ATerrainSelection::Lower(float delta)
{
    return Raise(-delta);
}

void ATerrainSelection::OnActivate()
{
    m_fUnk40 = 1.0f;
    m_ucFlags = 0;
    BuildCursor();
    TTask::OnActivate();
}

float ATerrainSelection::GetSelectedHeight()
{
    return AParkManager::GetTerrain()->GetHeightField()->GetHeight(m_oCenter.x, m_oCenter.y);
}
