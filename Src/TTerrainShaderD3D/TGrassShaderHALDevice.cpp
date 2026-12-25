// TGrassShaderHAL: what the device can do, and the shaders on it.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"

namespace Toshi {

void TGrassShaderHAL::OnDestroy()
{
    DestroyMeshType1();
    if (m_unkB0 != 0) {
        m_unkB0->DestroyResource();
        m_unkB0 = 0;
    }
    if (m_unk30 != 0) {
        m_unk30->DestroyResource();
        m_unk30 = 0;
    }
    m_unk40 = 0;
    TResource::OnDestroy();
}

void TGrassShaderHAL::Invalidate()
{
    if (IsValid() != true) {
        return;
    }
    if (m_bHighEndGrass == true) {
        TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
        renderer->GetD3DDevice()->DeleteVertexShader(m_dwVertexShader);
        m_dwVertexShader = 0xFFFFFFFF;
        renderer->GetD3DDevice()->DeletePixelShader(m_dwPixelShader);
        m_dwPixelShader = 0xFFFFFFFF;
    }
    InvalidateMeshType1();
    TResource::Invalidate();
}

void TGrassShaderHAL::EnableGrass(bool enable)
{
    if (IsCapableGrass(0)) {
        m_bGrass = enable;
    } else {
        m_bGrass = false;
    }
}

// Vertex and pixel shaders of version 1.1
bool TGrassShaderHAL::HighEndGrassCapable()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
    if (renderer->GetD3DDevice() != 0) {
        renderer->GetD3DDevice()->GetDeviceCaps(&caps);
    } else {
        if (renderer->GetD3DInterface() == 0) {
            return false;
        }
        renderer->GetD3DInterface()->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    if ((unsigned short)caps.VertexShaderVersion < 0x101U || (unsigned short)caps.PixelShaderVersion < 0x101U) {
        return false;
    }
    return true;
}

TObject* __stdcall TGrassShaderHAL::CreateObjectInPlace(void* memory)
{
    return new (memory) TGrassShaderHAL;
}

TObject* __stdcall TGrassShaderHAL::CreateObject()
{
    return new TGrassShaderHAL;
}

} // namespace Toshi
