// Sprite shader base classes (platform independent part).
#include "TSpriteShaderD3D.h"

namespace Toshi {

TSpriteMesh::TSpriteMesh()
{
    m_unk38 = 0;
    m_unk3C = 0;
    m_unk3E = 0;
    m_pVertexPool = 0;
    m_pIndexPool = 0;
    m_unk48[0] = 1.0f;
    m_unk48[1] = 1.0f;
    m_unk48[2] = 1.0f;
    m_unk48[3] = 1.0f;
    m_unk58[0] = 0;
    m_unk58[1] = 0;
    m_unk58[2] = 0;
    m_unk58[3] = 0;
}

TSpriteMesh::~TSpriteMesh()
{
}

TSpriteMaterial::TSpriteMaterial()
{
    m_unk44 = 0;
    m_unk48 = 0;
    m_pTexture = 0;
}

TSpriteMaterial::~TSpriteMaterial()
{
}

void TSpriteShader::OnDestroy()
{
    TShader::OnDestroy();
}

void TSpriteShader::SetMaterial(TSpriteMaterial* material)
{
    if (material != m_pMaterial) {
        m_pMaterial = material;
    }
}

void TSpriteShader::SetColour(const TGUIColour& colour)
{
    m_oColour = colour;
}

void TSpriteShader::SetFont(TGUIFont* font)
{
    m_pFont = font;
}

} // namespace Toshi
