// AMinimap: makes the texture of the map, empty at first, and draws the whole terrain into it.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "AApplication.h"
#include "AGUISystem.h"
#include "AMinimap.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "PGUIRenderer.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TSystem.h"
#include "TTextureFactory.h"

extern AApplication g_oTheApp;

void AMinimap::CreateTexture()
{
    m_pusPixels = new unsigned short[m_usWidth * m_usHeight];
    for (unsigned int i = 0; i < m_usWidth * m_usHeight; i++)
    {
        m_pusPixels[i] = m_usWaterColour;
    }
    Toshi::TTextureFactory* factory =
        static_cast<Toshi::TTextureFactory*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(18)));
    m_pTexture = factory->CreateTextureFromMemory(m_pusPixels, m_usWidth * m_usHeight * sizeof(unsigned short), 8, m_usWidth, m_usHeight);

    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_sTexture = guiSystem->GetTextureFactory()->GetTextureID(m_pTexture);
    m_unk20 = new Toshi::TGUITextureSection(m_sTexture, pool->Get("AMiniMap"), 0, 0, m_usWidth, m_usHeight, 0, false, false, false);

    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Refresh(0, 0, terrain->GetHeightField()->GetFieldSizeX() - 1, terrain->GetHeightField()->GetFieldSizeZ() - 1);
}
