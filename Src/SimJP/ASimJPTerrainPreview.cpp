// ASimJPTerrainPreview: the preview of an island shown when a park is set up.
#include "ASimJPTerrainPreview.h"
#include "TGUIScreen.h"
#include "TGUIDisplayContext.h"
#include "TGUITextureSection.h"
#include "TRandom.h"
#include "TKernelInterface.h"
#include "AAnimatableObject.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ATreeManager.h"
#include "ASimJPHeightField.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPTerrain.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;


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
    if (show != m_bShowTrees)
    {
        m_bShowTrees = show;
        if (!show)
        {
            ResetTrees();
        }
        else
        {
            GenTextureFromTerrain(true);
        }
    }
}

void ASimJPTerrainPreview::RotateIsland(bool rotate)
{
    m_bRotateIsland = rotate;
}

void ASimJPTerrainPreview::SetSeed(unsigned int seed)
{
    m_uiSeed = seed;
}

bool ASimJPTerrainPreview::OnGUIPaint(ASimJPTerrainPreview* preview, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    if (event->m_iPhase == 0)
    {
        preview->RenderSky(screen);
    }
    return true;
}

void ASimJPTerrainPreview::SetDefaultGenerationValuesFromCurrent()
{
    ASimJPHeightField::sm_uiDefaultSeed = m_uiSeed;
    ASimJPHeightField::sm_fDefaultIslandShapePower = m_fIslandShape;
    ASimJPHeightField::sm_iDefaultNoOfMountains = m_ucMountains;
    ASimJPHeightField::sm_iDefaultNoOfRivers = m_ucRiverCount;
    ASimJPHeightField::sm_iDefaultNoOfRiverJoins = m_ucRiverSize;
    ATreeManager::sm_iDefaultNoOfClumpingPoints = m_unk18;
    ATreeManager::sm_iDefaultClumpingDist = m_unk1C;
    ATreeManager::sm_fDefaultChanceOfTreesOutsideClump = m_unk20;
    ATreeManager::sm_fDefaultChanceOfTreesOnFlatGround = m_unk24;
    ATreeManager::sm_fDefaultChanceOfTreesOnSteepGround = m_unk28;
    ATreeManager::sm_fDefaultNoise = m_unk2C;
    ATreeManager::sm_fDefaultChanceOfAppearingHigh = m_unk30;
}

void ASimJPTerrainPreview::ResetTrees()
{
    for (Toshi::TNodeList<TreeNode>::Iterator it = m_oTrees.Begin(); it != Toshi::TNodeList<TreeNode>::Iterator(m_oTrees.End()); ++it)
    {
        it->m_pObject->SetVisible(false);
        it->m_pObject->SetRender(false, true);
    }
    m_oFreeTrees.Append(m_oTrees);
}

void ASimJPTerrainPreview::GenerateTrees()
{
    Toshi::THPTimer timer;
    timer.Update();
    timer.GetCurrent();
    ATreeManager::GenererateTreeRegions(0, m_uiSeed, m_iWidth, m_iHeight, m_ppTreeRegions[m_iTreeRegions], m_unk18, m_unk1C, m_unk20, m_unk24, m_unk28, m_unk30,
                                        m_unk2C);
    timer.Update();
    timer.GetCurrent();
}

void ASimJPTerrainPreview::AddBirds()
{
    Toshi::TVector3 position = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->GetFocalPoint();
    position.x += 300.0f;
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetParticleSystem();
    particleSystem->CreateBirds(position, Toshi::TVector3::VEC_POSX, g_oTheApp.GetRootTask()->GetRandom().GetFloat() * 0.4f + 0.6f,
                                static_cast<AParticleSystem::MESH>(0), true);
}

// Two textures side by side fill the screen
void ASimJPTerrainPreview::RenderSky(Toshi::TGUIScreen* screen)
{
    if (m_bRenderSky == true)
    {
        Toshi::TGUIColour colour((unsigned char)255, (unsigned char)255, (unsigned char)255, (unsigned char)255);
        int halfWidth = screen->GetScreen()->GetWidth() >> 1;
        int halfHeight = screen->GetScreen()->GetHeight() >> 1;
        screen->GetDisplayContext()->Imp_DrawTextureSection(m_unk64, colour, 0, 0, halfWidth, halfHeight, (Toshi::TGUIAlignment)3, (Toshi::TGUIAlignment)3);
        screen->GetDisplayContext()->Imp_DrawTextureSection(m_unk6C, colour, halfWidth, 0, halfWidth, halfHeight, (Toshi::TGUIAlignment)3, (Toshi::TGUIAlignment)3);
    }
}

// Makes the island with the chosen values, its trees and its picture
void ASimJPTerrainPreview::GenerateTerrain()
{
    ASimJPHeightFieldGeneration* generation = m_ppGenerations[m_iTreeRegions];
    generation->CreatePreviewIsland(m_iWidth, m_iHeight, m_uiSeed, ASimJPHeightField::sm_fDefaultBeachHeight, ASimJPHeightField::sm_fDefaultFalloff,
                                    m_fIslandShape, ASimJPHeightField::sm_fDefaultHillHeight, m_ucMountains,
                                    ASimJPHeightField::sm_iDefaultMaxMountainRadius, ASimJPHeightField::sm_iDefaultMaxMountainHeight >> 1,
                                    m_ucRiverCount, m_ucRiverSize, ASimJPHeightField::sm_fDefaultMinPercentBuildableLand,
                                    ASimJPHeightField::sm_fDefaultMaxPercentBuildableLand, 0.7f);
    m_pTerrain->Copy(m_ppGenerations[m_iTreeRegions]);
    GenerateTrees();
    GenTextureFromTerrain(m_bShowTrees);
    if (m_pBirds)
    {
        Toshi::TVector3 centre(static_cast<float>(m_pTerrain->GetHeightField()->GetFieldSizeX() / 2), 0.0f,
                               static_cast<float>(m_pTerrain->GetHeightField()->GetFieldSizeZ() / 2));
        Toshi::TVector3 position;
        position.Add(m_oUnk80, centre);
        position.y = -10.0f;
        m_pBirds->SetPosition(position);
    }
}
