// ASimJPTerrainPreview: the destructor.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "ASimJPTerrainPreview.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "AModelRepos.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "ASimJPHeightFieldGeneration.h"
#include "ASimJPTerrain.h"
#include "PGUIRenderer.h"
#include "TGUIScreen.h"
#include "TGUITextureSection.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

ASimJPTerrainPreview::~ASimJPTerrainPreview()
{
    m_oPaintListener.Disconnect();
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    delete m_unk64;
    delete m_unk6C;
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetParticleSystem();
    if (m_pBirds)
    {
        particleSystem->StopParticles(m_pBirds);
    }
    if (m_pUnk130)
    {
        particleSystem->StopParticles(m_pUnk130);
    }
    if (m_pUnk124)
    {
        m_pUnk124->DestroyResource();
    }
    if (m_sUnk68 != -1)
    {
        guiSystem->GetTextureFactory()->DestroyTexture(m_sUnk68);
    }
    if (m_sUnk70 != -1)
    {
        guiSystem->GetTextureFactory()->DestroyTexture(m_sUnk70);
    }
    for (unsigned int i = 0; i < m_uiNumTerrains; i++)
    {
        delete m_ppGenerations[i];
        delete m_ppTreeRegions[i];
    }
    delete[] m_ppGenerations;
    delete[] m_ppTreeRegions;
    if (m_pUnk40)
    {
        m_pUnk40->DestroyResource();
    }
    if (m_pUnk44)
    {
        m_pUnk44->DestroyResource();
    }
    delete m_pTerrain;
    m_oFreeTrees.DeleteAll();
    m_oTrees.DeleteAll();
    g_oTheApp.GetRootTask()->GetRenderInterface()->FlushDyingResources();
    g_oTheApp.GetRootTask()->GetRenderInterface()->FlushDyingResources();
    if (m_uiTreeModel != Toshi::TMath::MAXUINT)
    {
        g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos()->UnloadModel(m_uiTreeModel);
    }
}
