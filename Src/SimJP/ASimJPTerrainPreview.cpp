// ASimJPTerrainPreview: the preview of an island shown when a park is set up.
#include "ASimJPTerrainPreview.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASimJPTerrainPreview)

ACamera* ASimJPTerrainPreview::GetCamera()
{
    return m_pCamera;
}

void ASimJPTerrainPreview::CreateClouds()
{
}

void ASimJPTerrainPreview::RenderSky(bool render)
{
    m_bRenderSky = render;
}

void ASimJPTerrainPreview::SetIslandShape(float shape)
{
    m_fIslandShape = shape;
}

void ASimJPTerrainPreview::SetMountains(unsigned int mountains)
{
    m_ucMountains = mountains;
}

void ASimJPTerrainPreview::SetRivers(unsigned int count, unsigned int size)
{
    m_ucRiverCount = count;
    m_ucRiverSize = size;
}

void ASimJPTerrainPreview::SetTrees(int a, int b, float c, float d, float e, float f, float g)
{
    m_unk18 = a;
    m_unk1C = b;
    m_unk20 = c;
    m_unk24 = d;
    m_unk28 = e;
    m_unk2C = f;
    m_unk30 = g;
}

void ASimJPTerrainPreview::ShowTrees(bool show)
{
    if (show == m_bShowTrees)
        return;
    m_bShowTrees = show;
    if (show)
        GenTextureFromTerrain(true);
    else
        ResetTrees();
}

void ASimJPTerrainPreview::RotateIsland(bool rotate)
{
    m_bRotateIsland = rotate;
}

void ASimJPTerrainPreview::SetSeed(unsigned int seed)
{
    m_uiSeed = seed;
}
