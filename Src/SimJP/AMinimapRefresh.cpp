// AMinimap: draws a part of the terrain into the texture of the map.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "AApplication.h"
#include "AGUISystem.h"
#include "AMinimap.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "PGUIRenderer.h"
#include "TRenderInterface.h"
#include "TSystem.h"
#include "TTextureFactory.h"

extern AApplication g_oTheApp;

// Water and what is outside of the terrain have one colour, land another, and land next to water a third one
void AMinimap::Refresh(unsigned int startX, unsigned int startZ, unsigned int endX, unsigned int endZ)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int sizeX = terrain->GetHeightField()->GetFieldSizeX();
    unsigned int sizeZ = terrain->GetHeightField()->GetFieldSizeZ();
    int left = startX >> m_usShift;
    int top = startZ >> m_usShift;
    int right = endX >> m_usShift;
    int bottom = endZ >> m_usShift;
    if (right >= m_usWidth)
    {
        right = m_usWidth - 1;
    }
    if (bottom >= m_usHeight)
    {
        bottom = m_usHeight - 1;
    }
    int lastRow = m_usHeight - 1;
    int x;
    int z;
    for (z = top; z <= bottom; z++)
    {
        unsigned int terrainZ = z << m_usShift;
        for (x = left; x <= right; x++)
        {
            unsigned int terrainX = x << m_usShift;
            if (terrain->IsWater(terrainX, terrainZ) || terrainX >= sizeX || terrainZ >= sizeZ)
            {
                m_pusPixels[(lastRow - z) * m_usWidth + x] = m_usWaterColour;
            }
            else
            {
                m_pusPixels[(lastRow - z) * m_usWidth + x] = m_usLandColour;
            }
        }
    }
    for (z = top; z <= bottom; z++)
    {
        for (x = left; x <= right; x++)
        {
            int index = m_usWidth * z + x;
            if (m_pusPixels[index] == m_usLandColour
                && ((x > 0 && m_pusPixels[index - 1] == m_usWaterColour) || (x < m_usWidth - 1 && m_pusPixels[index + 1] == m_usWaterColour)
                    || (z > 0 && m_pusPixels[index - m_usWidth] == m_usWaterColour)
                    || (z < m_usHeight - 1 && m_pusPixels[index + m_usWidth] == m_usWaterColour)))
            {
                m_pusPixels[index] = m_usCoastColour;
            }
        }
    }

    if (m_pTexture != 0)
    {
        m_pTexture->DestroyResource();
        m_pTexture = 0;
    }
    Toshi::TSystem::GetCStringPool();
    Toshi::TTextureFactory* factory =
        static_cast<Toshi::TTextureFactory*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(18)));
    m_pTexture = factory->CreateTextureFromMemory(m_pusPixels, m_usHeight * m_usWidth * 2, 8, m_usWidth, m_usHeight);
    g_oTheApp.GetRootTask()->GetGUISystem()->GetTextureFactory()->ReplaceTexture(m_sTexture, m_pTexture);
}
