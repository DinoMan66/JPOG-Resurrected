// ATerrainSelection: the cursor, its colour and the obstructions.
#define TQLIST_FORM 1
#include "ATerrainSelection.h"
#include "TMath.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ATreeManager.h"
#include "TTerrainInterface.h"

bool ATerrainSelection::Level(bool refresh)
{
    return Level(AParkManager::GetTerrain()->GetHeightField()->GetHeight(m_oCenter.x, m_oCenter.y), refresh);
}

void ATerrainSelection::OnDeactivate()
{
    AParkManager::GetTerrain()->DestroyDecal(m_pDecal);
    m_pDecal = 0;
    TTask::OnDeactivate();
    m_bRenderMesh = false;
    m_eSelectionType = static_cast<eTerrainSelectTypeEnum>(7);
}

void ATerrainSelection::RenderTerrainMesh(float x1, float z1, float x2, float z2, float x3, float z3, float x4, float z4, ASimJPHeightField::TERRAIN_TYPE type)
{
    m_afMeshBounds[0] = x1;
    m_afMeshBounds[1] = z1;
    m_afMeshBounds[2] = x2;
    m_afMeshBounds[3] = z2;
    m_afMeshBounds[4] = x3;
    m_afMeshBounds[5] = z3;
    m_afMeshBounds[6] = x4;
    m_afMeshBounds[7] = z4;
    m_bRenderMesh = true;
    m_eMeshTerrainType = type;
}

void ATerrainSelection::AddTerraformObstruction(unsigned int x, unsigned int z)
{
    if (m_uiNumTerraformObstructions >= 10)
    {
        return;
    }
    m_auiObstructionX[m_uiNumTerraformObstructions] = x;
    m_auiObstructionZ[m_uiNumTerraformObstructions] = z;
    m_uiNumTerraformObstructions++;
}

void ATerrainSelection::RefreshTrees(unsigned int x1, unsigned int z1, unsigned int x2, unsigned int z2)
{
    ATreeManager* trees = AParkManager::GetTreeManager();
    for (unsigned int x = x1 >> 4; x <= x2 >> 4; x++)
    {
        for (unsigned int z = z1 >> 4; z <= z2 >> 4; z++)
        {
            trees->CalcSteepness(x, z);
        }
    }
    trees->ResetCacheRegion(x1, z1, x2, z2, true);
}

void ATerrainSelection::SetColour(const Toshi::TVector3& colour)
{
    m_oColour = colour;
    if (m_pDecal)
    {
        m_pDecal->SetColour(m_oColour);
    }
}

void ATerrainSelection::SetCircleSelection(const Toshi::TVector2& center, unsigned int width, unsigned int height)
{
    m_eSelectionType = TERRAIN_SELECT_CIRCLE;
    m_oCenter = center;
    m_uiWidth = width;
    m_uiHeight = height;
    BuildCursor();
}

// Nothing happens once all of the foot prints are in use
void ATerrainSelection::AddUIFootPrint(unsigned int x, unsigned int y, eUIRot rotation, float alpha, const Toshi::TVector3& colour, Toshi::TMaterial* material)
{
    if (m_oFreeFootPrints.IsEmpty())
    {
        return;
    }
    UIFootPrint* footPrint = m_oFreeFootPrints.RemoveHead();
    footPrint->m_usX = x;
    footPrint->m_usY = y;
    footPrint->m_pMaterial = material;
    footPrint->m_eRotation = rotation;
    footPrint->m_oColour = colour;
    Toshi::TMath::Clip(footPrint->m_oColour.x, 0.0f, 1.0f);
    Toshi::TMath::Clip(footPrint->m_oColour.y, 0.0f, 1.0f);
    Toshi::TMath::Clip(footPrint->m_oColour.z, 0.0f, 1.0f);
    footPrint->m_fAlpha = alpha;
    for (Toshi::TQList<UIFootPrint>::Iterator it = m_oFootPrints.Begin(); it != Toshi::TQList<UIFootPrint>::Iterator(m_oFootPrints.End()); ++it)
    {
        if (material <= it->m_pMaterial)
        {
            footPrint->InsertBefore(it);
            return;
        }
    }
    m_oFootPrints.InsertTail(footPrint);
}
