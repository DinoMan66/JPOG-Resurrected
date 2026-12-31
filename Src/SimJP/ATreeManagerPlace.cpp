// ATreeManager: puts trees into a UI block of the terrain.
#include "ATreeManager.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "TMath.h"

// The trees make the block dense and the blocks around it, inside of the terrain, a little less
void ATreeManager::PlaceTrees(unsigned int x, unsigned int z, TREETYPE type)
{
    Toshi::THeightField* heightField = AParkManager::GetTerrain()->GetHeightField();
    bool isFirstX = x == 0;
    bool isFirstZ = z == 0;
    bool isLastX = x + ASimJPTerrain::s_uiTerrainUIBlockSize >= heightField->GetFieldSizeX();
    bool isLastZ = z + ASimJPTerrain::s_uiTerrainUIBlockSize >= heightField->GetFieldSizeZ();
    unsigned int index = (x >> ASimJPTerrain::s_uiTerrainUIShift) + (z >> ASimJPTerrain::s_uiTerrainUIShift) * m_iDensityWidth;
    m_pDensity[index] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index] + m_uiDensityCentre);
    if (!isFirstX)
    {
        m_pDensity[index - 1] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index - 1] + m_uiDensitySide);
    }
    if (!isLastX)
    {
        m_pDensity[index + 1] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index + 1] + m_uiDensitySide);
    }
    if (!isFirstZ)
    {
        m_pDensity[index - m_iDensityWidth] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index - m_iDensityWidth] + m_uiDensitySide);
    }
    if (!isLastZ)
    {
        m_pDensity[index + m_iDensityWidth] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index + m_iDensityWidth] + m_uiDensitySide);
    }
    if (!isFirstX && !isFirstZ)
    {
        m_pDensity[index - m_iDensityWidth - 1] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index - m_iDensityWidth - 1] + m_uiDensityCorner);
    }
    if (!isFirstX && !isLastZ)
    {
        m_pDensity[index + m_iDensityWidth - 1] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index + m_iDensityWidth - 1] + m_uiDensityCorner);
    }
    if (!isLastX && !isFirstZ)
    {
        m_pDensity[index - m_iDensityWidth + 1] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index - m_iDensityWidth + 1] + m_uiDensityCorner);
    }
    if (!isLastX && !isLastZ)
    {
        m_pDensity[index + m_iDensityWidth + 1] = Toshi::TMath::Min<unsigned int>(0xFF, m_pDensity[index + m_iDensityWidth + 1] + m_uiDensityCorner);
    }
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    if (type == TREETYPE_MODERN)
    {
        terrain->SetUIFlags(x, z, ASimJPTerrain::s_uiModernTree);
    }
    else if (type == TREETYPE_PALEO)
    {
        terrain->SetUIFlags(x, z, ASimJPTerrain::s_uiPaleoTree);
    }
    ResetCacheRegion(x - 10, z - 10, x + 10, z + 10, true);
    ApplyAnimation(x, z, static_cast<TREEANIMATIONTYPE>(1), -1.0f, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSZ, 0.0f);
}

// Takes the density of the trees of the block away again; a block around it that has none left loses its trees too.
// The original handles the block to the left twice, and clears its trees whenever one of the others is empty.
void ATreeManager::RemoveTrees(unsigned int x, unsigned int z)
{
    Toshi::THeightField* heightField = AParkManager::GetTerrain()->GetHeightField();
    bool isFirstX = x == 0;
    bool isFirstZ = z == 0;
    bool isLastX = x + ASimJPTerrain::s_uiTerrainUIBlockSize >= heightField->GetFieldSizeX();
    bool isLastZ = z + ASimJPTerrain::s_uiTerrainUIBlockSize >= heightField->GetFieldSizeZ();
    unsigned int index = (x >> ASimJPTerrain::s_uiTerrainUIShift) + (z >> ASimJPTerrain::s_uiTerrainUIShift) * m_iDensityWidth;
    m_pDensity[index] = 0;
    if (!isFirstX)
    {
        if (m_pDensity[index - 1] > m_uiDensitySide)
        {
            m_pDensity[index - 1] -= m_uiDensitySide;
        }
        else
        {
            m_pDensity[index - 1] = 0;
            if (AParkManager::GetTerrain()->IsTree(x - ASimJPTerrain::s_uiTerrainUIBlockSize, z))
            {
                AParkManager::GetTerrain()->SetUIFlags(x - ASimJPTerrain::s_uiTerrainUIBlockSize, z, 0);
            }
        }
    }
    bool inside = true;
    int offsetX = 0;
    int offsetZ = 0;
    unsigned int amount = 0;
    for (int i = 0; i < 8; i++)
    {
        switch (i)
        {
        case 0:
            inside = !isFirstX;
            offsetX = -1;
            offsetZ = 0;
            amount = m_uiDensitySide;
            break;
        case 1:
            inside = !isLastX;
            offsetX = 1;
            offsetZ = 0;
            amount = m_uiDensitySide;
            break;
        case 2:
            inside = !isLastZ;
            offsetX = 0;
            offsetZ = 1;
            amount = m_uiDensitySide;
            break;
        case 3:
            inside = !isFirstZ;
            offsetX = 0;
            offsetZ = -1;
            amount = m_uiDensitySide;
            break;
        case 4:
            inside = !isFirstX && !isFirstZ;
            offsetX = -1;
            offsetZ = -1;
            amount = m_uiDensityCorner;
            break;
        case 5:
            inside = !isFirstX && !isLastZ;
            offsetX = -1;
            offsetZ = 1;
            amount = m_uiDensityCorner;
            break;
        case 6:
            inside = !isLastX && !isFirstZ;
            offsetX = 1;
            offsetZ = -1;
            amount = m_uiDensityCorner;
            break;
        case 7:
            inside = !isLastX && !isLastZ;
            offsetX = 1;
            offsetZ = 1;
            amount = m_uiDensityCorner;
            break;
        }
        if (inside)
        {
            unsigned char& density = m_pDensity[index + (offsetZ * m_iDensityWidth + offsetX)];
            if (density > amount)
            {
                density -= amount;
            }
            else
            {
                density = 0;
                if (AParkManager::GetTerrain()->IsTree(x - ASimJPTerrain::s_uiTerrainUIBlockSize, z))
                {
                    AParkManager::GetTerrain()->SetUIFlags(x - ASimJPTerrain::s_uiTerrainUIBlockSize, z, 0);
                }
                if (AParkManager::GetTerrain()->IsTree(x + offsetX * 8, z + offsetZ * 8))
                {
                    AParkManager::GetTerrain()->SetUIFlags(x + offsetX * 8, z + offsetZ * 8, 0);
                }
            }
        }
    }
    ApplyAnimation(x, z, static_cast<TREEANIMATIONTYPE>(2), -1.0f, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSZ, 0.0f);
}
