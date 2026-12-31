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
    m_unk48 = 1.0f;
    m_unk4C = 1.0f;
    m_unk50 = 1.0f;
    m_unk54 = 1.0f;
    m_unk58 = 0;
    m_unk5C = 0;
    m_unk60 = 0;
    m_unk64 = 0;
}

TSpriteMesh::~TSpriteMesh()
{
}

TSpriteMaterial::TSpriteMaterial()
{
    m_unk44 = 0;
    m_unk48 = 0;
    m_apTextures[0] = 0;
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

void TSpriteMesh::f10001f20(TVertexPoolResourceInterface* pool)
{
    m_pVertexPool = pool;
}

void TSpriteMesh::f10001f10(TIndexPoolResourceInterface* pool)
{
    m_pIndexPool = pool;
}

TIndexPoolResourceInterface* TSpriteMesh::f10001f30()
{
    return m_pIndexPool;
}

TVertexPoolResourceInterface* TSpriteMesh::f10001f40()
{
    return m_pVertexPool;
}

} // namespace Toshi
