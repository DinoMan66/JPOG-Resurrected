// AGUIPicture (SimJP.exe): the constructor.
#include "AGUIRenderClasses.h"
#include "TShader.h"

AGUIPicture::AGUIPicture()
    : m_usNumTiles(0), m_usNumTextures(0), m_pTiles(0), m_pTextures(0), m_pShader(0)
{
}

AGUIPicture::SplitTile::SplitTile()
    : m_pTexture(0)
{
}

AGUIPicture::SplitTile::~SplitTile()
{
}

AGUIPicture::SplitTexture::~SplitTexture()
{
    if (m_pMaterial)
    {
        m_pMaterial->DestroyResource();
    }
    if (m_pTexture)
    {
        m_pTexture->DestroyResource();
    }
}
