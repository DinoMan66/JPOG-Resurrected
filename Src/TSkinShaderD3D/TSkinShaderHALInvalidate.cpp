// TSkinShaderHAL: gives the shaders or the buffers back to the device.
#include "TSkinShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

void TSkinShaderHAL::Invalidate()
{
    if (IsValid() != true)
    {
        return;
    }
    TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
    if (IsHighEndSkinning())
    {
        renderer->GetD3DDevice()->DeleteVertexShader(m_dwVertexShader);
        m_dwVertexShader = 0xFFFFFFFF;
        if (m_dwPixelShader != 0xFFFFFFFF)
        {
            renderer->GetD3DDevice()->DeletePixelShader(m_dwPixelShader);
            m_dwPixelShader = 0xFFFFFFFF;
        }
        if (m_unk5C != 0xFFFFFFFF)
        {
            renderer->GetD3DDevice()->DeletePixelShader(m_unk5C);
            m_unk5C = 0xFFFFFFFF;
        }
        if (m_unk60 != 0xFFFFFFFF)
        {
            renderer->GetD3DDevice()->DeletePixelShader(m_unk60);
            m_unk60 = 0xFFFFFFFF;
        }
    }
    else
    {
        m_oBuffers.DeleteAll();
    }
    TShader::Invalidate();
}

} // namespace Toshi
