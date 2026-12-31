// TTerrainShaderHAL: creation, and what the simple terrain shader needs.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "D3DLockedRect.h"
#include "TNewDelete.h"
#include "TRenderContext.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

// The shader is put into the tree again, now behind the other children of its parent
bool TTerrainShaderHAL::Create()
{
    TResource* parent = Parent();
    GetRenderer()->GetResourceTree()->Remove(*this, false);
    GetRenderer()->GetResourceTree()->Insert(parent, this);
    EnableHighEndTerrain(true);
    if (!IsHighEndTerrain())
    {
        EnableTerrainDetailPass(true);
    }
    EnableHighEndWater(true);
    return f10001000();
}

bool TTerrainShaderHAL::GetLowEndTerrainCaps()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (device)
    {
        D3DCAPS8 caps;
        device->GetDeviceCaps(&caps);
        m_uiMaxTextureWidth = caps.MaxTextureWidth;
        m_uiMaxTextureHeight = caps.MaxTextureHeight;
        unsigned int size = caps.MaxTextureWidth < caps.MaxTextureHeight ? caps.MaxTextureWidth : caps.MaxTextureHeight;
        if (size > 1024)
        {
            size = 1024;
        }
        // the exponent of the number is its logarithm
        float value = static_cast<float>(static_cast<int>(size));
        m_iLowEndTextureShift = (*reinterpret_cast<int*>(&value) >> 23) - 127;
        m_uiLowEndTextureSize = 1 << m_iLowEndTextureShift;
        m_fLowEndTextureScale = m_uiLowEndTextureSize * (1.0f / 1024.0f);
    }
    return false;
}

// The four colours go into a texture of 4 x 1 pixels
void TTerrainShaderHAL::SetLowEndSkyCols(const TVector3& frontBottom, const TVector3& frontTop, const TVector3& backTop, const TVector3& backBottom)
{
    if (m_unk20C)
    {
        D3DSURFACE_DESC description;
        if (m_unk20C->GetLevelDesc(0, &description) == 0)
        {
            unsigned short (TTerrainShaderHAL::*convert)(const TVector3& colour);
            switch (description.Format)
            {
            case 0x17:
                convert = &TTerrainShaderHAL::ConvertToR5G6B5;
                break;
            case 0x19:
                convert = &TTerrainShaderHAL::ConvertToA1R5G5B5;
                break;
            case 0x1A:
                convert = &TTerrainShaderHAL::ConvertToA4R4G4B4;
                break;
            default:
                return;
            }
            m_unk594 = (this->*convert)(frontBottom);
            m_unk596 = (this->*convert)(frontTop);
            m_unk598 = (this->*convert)(backTop);
            m_unk59A = (this->*convert)(backBottom);
            D3DLOCKED_RECT lockedRect;
            m_unk20C->LockRect(0, &lockedRect, 0, 0);
            short* pixels = static_cast<short*>(lockedRect.pBits);
            pixels[0] = m_unk594;
            pixels[1] = m_unk596;
            pixels[2] = m_unk598;
            pixels[3] = m_unk59A;
            m_unk20C->UnlockRect(0);
        }
    }
}

unsigned int TTerrainShaderHAL::CalcFogColour()
{
    TRenderContext* context = GetRenderer()->GetCurrentRenderContext();
    m_uiFogColour = 0xFF000000;
    m_uiFogColour |= static_cast<unsigned int>(context->GetFogColour().x * 255.0f) << 16;
    m_uiFogColour |= static_cast<unsigned int>(context->GetFogColour().y * 255.0f) << 8;
    m_uiFogColour |= static_cast<unsigned int>(context->GetFogColour().z * 255.0f);
    return m_uiFogColour;
}

} // namespace Toshi
