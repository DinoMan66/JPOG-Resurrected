// Sprite shader, Direct3D version: class functions, accessors and empty overrides.
#include "TSpriteShaderD3D.h"
#include "TNewDelete.h"

namespace Toshi {

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSpriteMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSpriteMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSpriteShaderHAL)

TSpriteShaderHAL* TSpriteMaterialHAL::GetShader()
{
    return static_cast<TSpriteShaderHAL*>(m_pShader);
}

TRenderD3DInterface* TSpriteMaterialHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

TSpriteMaterialHAL* TSpriteMeshHAL::GetMaterial()
{
    return static_cast<TSpriteMaterialHAL*>(m_pMaterial);
}

TSpriteShaderHAL* TSpriteMeshHAL::GetShader()
{
    return static_cast<TSpriteShaderHAL*>(m_pShader);
}

unsigned long TSpriteShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

void TSpriteShaderHAL::RenderString(const TWString&, const TVector2&, const TVector2&, float, float)
{
}

void TSpriteShaderHAL::RenderString(const TWString&, const TVector2&)
{
}

void TSpriteShaderHAL::SetClip(TVector2, TVector2)
{
}

void TSpriteShaderHAL::SetDepthTest(CompareFunction)
{
}

void TSpriteShaderHAL::SetAlphaBlendOp(BlendOp)
{
}

void TSpriteShaderHAL::SetAlphaBlendMode(BlendMode, BlendMode)
{
}

void TSpriteShaderHAL::SetAlphaTest(CompareFunction, float)
{
}

void TSpriteShaderHAL::SetClipEnabled(bool)
{
}

void TSpriteShaderHAL::SetDepthReadEnabled(bool)
{
}

void TSpriteShaderHAL::SetDepthWriteEnabled(bool)
{
}

void TSpriteShaderHAL::SetAlphaBlendEnabled(bool)
{
}

void TSpriteShaderHAL::SetAlphaTestEnabled(bool)
{
}

TIndexPoolResourceInterface* TSpriteShaderHAL::GetIndexPool()
{
    return m_pIndexPool;
}

TVertexPoolResourceInterface* TSpriteShaderHAL::GetVertexPool()
{
    return m_pVertexPool;
}

TSpriteShaderOrderTable* TSpriteShaderHAL::GetOrderTable()
{
    return &m_oOrderTable;
}

void TSpriteShaderHAL::BatchRenderRectangle(BatchHandle&, const TVector2&, const TVector2&, float, const TVector2&, const TVector2&)
{
}

TRenderD3DInterface* TSpriteShaderHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

unsigned int TSpriteShaderOrderTable::GetNumRendPackets()
{
    return m_uiNumRenderPackets;
}

unsigned int TSpriteShaderOrderTable::GetMaxRendPackets()
{
    return m_uiMaxRenderPackets;
}


} // namespace Toshi
