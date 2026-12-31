// AGUIMatLibPicture: loads and frees the pieces of the picture.
#include "AGUIRenderClasses.h"
#include "TMaterialLibrary.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TShader.h"

void AGUIMatLibPicture::Flush()
{
    if (m_usNumTiles != 0)
    {
        if (m_pTextures)
        {
            delete[] m_pTextures;
        }
        m_pTextures = 0;
        m_usNumTextures = 0;
        if (m_pTiles)
        {
            delete[] m_pTiles;
        }
        m_pTiles = 0;
        m_usNumTiles = 0;
        UnloadMaterialLibrary();
    }
}

void AGUIMatLibPicture::Cache()
{
    if (m_usNumTiles > 0 || !m_oFileName.GetString(0))
    {
        return;
    }
    m_usNumTiles = split_tile_count;
    m_pTiles = new SplitTile[m_usNumTiles];
    m_usNumTextures = split_texture_count;
    m_pTextures = new SplitTexture[m_usNumTextures];
    LoadMaterialLibrary();
    static const Toshi::TClass* s_pMaterialClass = Toshi::TClass::Find("TSpriteMaterial", &Toshi::TMaterial::m_sClass);
    Toshi::TCString name;
    Toshi::TMaterialLibraryManager* manager = Toshi::TRenderInterface::GetRenderer()->GetMaterialLibraryManager();
    for (int i = 0; i < m_usNumTextures; i++)
    {
        name.Format("%s_%d", m_oName.GetString(0), i + 1);
        m_pTextures[i].m_pMaterial = manager->GetMaterial(name.GetString(0));
        m_pTextures[i].m_pTexture = 0;
    }
    for (int tile = 0; tile < m_usNumTiles; tile++)
    {
        m_pTiles[tile].m_pTexture = &m_pTextures[split_rules[tile].m_iTexture];
        m_pTiles[tile].m_fLeft = split_rules[tile].m_fLeft;
        m_pTiles[tile].m_fTop = split_rules[tile].m_fTop;
        m_pTiles[tile].m_fRight = split_rules[tile].m_fRight;
        m_pTiles[tile].m_fBottom = split_rules[tile].m_fBottom;
        m_pTiles[tile].m_fLeftU = split_rules[tile].m_fLeftU;
        m_pTiles[tile].m_fTopV = split_rules[tile].m_fTopV;
        m_pTiles[tile].m_fRightU = split_rules[tile].m_fRightU;
        m_pTiles[tile].m_fBottomV = split_rules[tile].m_fBottomV;
    }
}
