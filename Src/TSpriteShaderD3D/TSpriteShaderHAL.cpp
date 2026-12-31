// Sprite shader, Direct3D version: class functions, accessors and empty overrides.
#define TSPRITESHADERD3D_EXPORTS
#include "TSpriteShaderD3D.h"
#include "TRenderContext.h"
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TRenderPacket.h"
#include "TVertexPoolResourceInterface.h"
#include "TIndexPoolResourceInterface.h"
#include "TTextureResourceHAL.h"

namespace Toshi {

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSpriteMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSpriteMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSpriteShaderHAL)

TSpriteMaterialHAL::~TSpriteMaterialHAL()
{
}

TSpriteMeshHAL::~TSpriteMeshHAL()
{
}

TSpriteShaderOrderTable::TSpriteShaderOrderTable(TSpriteShaderHAL* shader, unsigned int, unsigned int maxRenderPackets)
    : m_pShader(shader),
      m_uiMaxRenderPackets(maxRenderPackets),
      m_uiNumRenderPackets(0),
      m_pRenderPackets(0)
{
    m_pRenderPackets = new TRenderPacket[maxRenderPackets];
}

TSpriteShaderOrderTable::~TSpriteShaderOrderTable()
{
    if (m_pRenderPackets != 0)
    {
        delete[] m_pRenderPackets;
        m_pRenderPackets = 0;
    }
}

TSpriteShaderHAL* TSpriteShaderOrderTable::GetShader()
{
    return m_pShader;
}

TRenderPacket* TSpriteShaderOrderTable::AllocRenderPacket()
{
    TRenderPacket* packet = &m_pRenderPackets[m_uiNumRenderPackets++];
    if (m_uiNumRenderPackets == m_uiMaxRenderPackets)
    {
        return 0;
    }
    return packet;
}

TSpriteShaderHAL::TSpriteShaderHAL()
    : m_dwVertexShader(0xFFFFFFFF),
      m_unk12C(true),
      m_oOrderTable(this, 1000, 5000),
      m_pVertexPool(0),
      m_pIndexPool(0),
      m_unk148(true)
{
}

TSpriteShaderHAL::~TSpriteShaderHAL()
{
}

void TSpriteShaderHAL::Invalidate()
{
    if (IsValid() == true)
    {
        TRenderD3DInterface* renderer = GetRenderer();
        if (m_unk12C)
        {
            renderer->GetD3DDevice()->DeleteVertexShader(m_dwVertexShader);
        }
        m_dwVertexShader = 0xFFFFFFFF;
        TResource::Invalidate();
    }
}

TSpriteMaterial* TSpriteShaderHAL::CreateMaterial(const char* name)
{
    Validate();
    TSpriteMaterialHAL* material = (TSpriteMaterialHAL*)m_pRenderer->CreateResource(&TSpriteMaterialHAL::m_sClass, name, this);
    material->SetShader(this);
    material->SetFlag(1, true);
    return material;
}

TSpriteMesh* TSpriteShaderHAL::CreateMesh(const char* name)
{
    Validate();
    TSpriteMeshHAL* mesh = (TSpriteMeshHAL*)m_pRenderer->CreateResource(&TSpriteMeshHAL::m_sClass, name, this);
    mesh->SetShader(this);
    return mesh;
}

bool TSpriteShaderHAL::OnLostDevice()
{
    Invalidate();
    m_pVertexPool->DestroyResource();
    m_pIndexPool->DestroyResource();
    m_pVertexPool = 0;
    m_pIndexPool = 0;
    return true;
}

bool TSpriteShaderHAL::SupportsMipMapLODBias()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = GetRenderer();
    if (renderer->GetD3DDevice() != 0)
    {
        renderer->GetD3DDevice()->GetDeviceCaps(&caps);
    }
    else
    {
        if (renderer->GetD3DInterface() == 0)
        {
            return false;
        }
        renderer->GetD3DInterface()->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    return (caps.RasterCaps & D3DPRASTERCAPS_MIPMAPLODBIAS) != 0;
}

TSpriteMaterialHAL::TSpriteMaterialHAL()
{
    m_apTextures[0] = 0;
}

TSpriteMeshHAL::TSpriteMeshHAL()
{
}

bool TSpriteMeshHAL::Create(unsigned int maxVertices, unsigned short, unsigned short)
{
    m_unk38 = maxVertices;
    m_pVertexPool = GetShader()->GetVertexPool();
    m_pIndexPool = GetShader()->GetIndexPool();
    return TResource::Create();
}

void TSpriteShaderHAL::OnDestroy()
{
    TSpriteShader::OnDestroy();
}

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

void TSpriteShaderHAL::BatchRenderRectangle(BatchHandle&, const TVector2&, const TVector2&, float, const TVector2&, const TVector2&)
{
}

unsigned int TSpriteShaderOrderTable::GetNumRendPackets()
{
    return m_uiNumRenderPackets;
}

unsigned int TSpriteShaderOrderTable::GetMaxRendPackets()
{
    return m_uiMaxRenderPackets;
}

void TSpriteShaderOrderTable::Render()
{
    for (unsigned int i = 0; i < m_uiNumRenderPackets; i++) {
        m_pShader->Render(&m_pRenderPackets[i]);
    }
    m_uiNumRenderPackets = 0;
}

// Makes the two untextured materials that lines and filled rectangles are drawn with
bool TSpriteShaderHAL::Create()
{
    OnResetDevice();
    bool created = TSpriteShader::Create();
    if (created) {
        m_pLineMaterial = CreateMaterial("LineMat");
        m_pLineMaterial->vf13(1);
        m_pLineMaterial->vf12(1);
        m_pFillMaterial = CreateMaterial("FillMat");
        m_pFillMaterial->vf12(1);
    }
    return created;
}

// Makes 'count' meshes in one block of memory
TSpriteMesh* TSpriteShaderHAL::CreateMesh(int count, int& stride)
{
    TSpriteMeshHAL* meshes = (TSpriteMeshHAL*)tmalloc(count * (int)sizeof(TSpriteMeshHAL), 0, -1);
    for (int i = 0; i < count; i++) {
        TSpriteMeshHAL* mesh = (TSpriteMeshHAL*)m_pRenderer->CreateResourceInPlace(&TSpriteMeshHAL::m_sClass, &meshes[i], 0, this);
        mesh->SetShader(this);
    }
    stride = sizeof(TSpriteMeshHAL);
    return meshes;
}

void TSpriteShaderHAL::BeginMeshGeneration()
{
    m_pIndexPool->Lock((TIndexPoolResourceInterface::LockBuffer*)m_oIndexLock);
    m_pVertexPool->Lock((TVertexPoolResourceInterface::LockBuffer*)m_oVertexLock);
    TSpriteShader::BeginMeshGeneration();
}

void TSpriteShaderHAL::EndMeshGeneration()
{
    TSpriteShader::EndMeshGeneration();
    m_pIndexPool->Unlock(m_iNumIndices);
    m_pVertexPool->Unlock(m_iNumVertices);
}

void TSpriteShaderHAL::RenderRectangle(const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& d, float depth)
{
    TSpriteShader::RenderRectangle(a, b, c, d, depth);
}

void TSpriteShaderHAL::SetFont(TGUIFont* font)
{
    TSpriteShader::SetFont(font);
}

void TSpriteShaderHAL::SetColour(const TGUIColour& colour)
{
    TSpriteShader::SetColour(colour);
}

void TSpriteShaderHAL::SetMaterial(TSpriteMaterial* material)
{
    TSpriteShader::SetMaterial(material);
}

void TSpriteMaterialHAL::PostRender()
{
    IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice();
    device->SetTexture(0, 0);
    if (m_uiFlags & 1) {
        device->SetRenderState(D3DRS_CULLMODE, 2);
    }
    static_cast<TRenderD3DInterface*>(m_pRenderer)->SetTextureAddressMode(0, 0);
    device->SetTexture(0, 0);
    device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
}

extern const unsigned long g_1000a100[];        // the byte code of the vertex shader

bool TSpriteShaderHAL::Validate()
{
    if (!IsValid())
    {
        m_unk148 = SupportsMipMapLODBias();
        IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
        if (device == 0)
        {
            return false;
        }
        if (device->CreateVertexShader(SHADERDECL, g_1000a100, &m_dwVertexShader, 0) >= 0)
        {
            m_unk12C = true;
        }
        else
        {
            m_unk12C = false;
            m_dwVertexShader = 0x142;           // D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1
        }
        return TResource::Validate();
    }
    return true;
}

void TSpriteShaderHAL::Flush()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    TRenderD3DInterface::TD3DAssert(device->SetVertexShader(GetVertexShaderHandle()), 0);
    device->SetPixelShader(0);
    device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
    device->SetRenderState(D3DRS_ALPHAREF, 0);
    device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
    device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_CURRENT);
    device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TEXTURE);
    device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
    if (m_unk148 == true)
    {
        device->SetTextureStageState(0, D3DTSS_MIPMAPLODBIAS, 0xC0000000);      // the bits of -2.0f
    }
    device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    device->SetRenderState(D3DRS_SPECULARENABLE, 0);
    device->SetRenderState(D3DRS_LIGHTING, 0);
    m_oOrderTable.Render();
    if (m_unk148 == true)
    {
        device->SetTextureStageState(0, D3DTSS_MIPMAPLODBIAS, 0);
    }
    device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
}

void TSpriteMaterialHAL::PreRender()
{
    IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice();
    TTextureResourceHAL* texture = static_cast<TTextureResourceHAL*>(m_apTextures[0]);
    if (texture != 0)
    {
        texture->Validate();
        if (texture->GetD3DTexture() != 0)
        {
            device->SetTexture(0, texture->GetD3DTexture());
            static_cast<TRenderD3DInterface*>(m_pRenderer)->SetTextureAddressMode(0, texture->m_eAddressMode);
        }
    }
    else
    {
        device->SetTexture(0, 0);
    }
    if (m_uiFlags & 1)
    {
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    }
    switch (m_unk48)
    {
    case 0:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
        break;
    case 2:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        break;
    case 3:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        break;
    case 1:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        break;
    case 6:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
        break;
    }
}

bool TSpriteMeshHAL::Render()
{
    if (!TMesh::Render())
    {
        return false;
    }
    TRenderContext* context = TResource::GetRenderer()->GetCurrentRenderContext();
    TRenderPacket* packet = GetShader()->GetOrderTable()->AllocRenderPacket();
    packet->SetMesh(this);
    packet->SetModelViewMatrix(context->GetModelViewMatrix());
    return true;
}

} // namespace Toshi
