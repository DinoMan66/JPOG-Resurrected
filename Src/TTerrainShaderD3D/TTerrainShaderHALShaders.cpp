// TTerrainShaderHAL::CreateShaders: the vertex and pixel shaders of the terrain, the sky and the water.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"

namespace Toshi {

// the byte code of the shaders
extern const unsigned long g_100422c0[];
extern const unsigned long g_10042b00[];
extern const unsigned long g_10042c60[];
extern const unsigned long g_10043ca0[];
extern const unsigned long g_10043ee0[];
extern const unsigned long g_10043600[];
extern const unsigned long g_10043be0[];
extern const unsigned long g_100430c0[];
extern const unsigned long g_10042dc0[];
extern const unsigned long g_10043000[];
extern const unsigned long g_10048ac0[];
extern const unsigned long g_10048c00[];
extern const unsigned long g_10048d80[];
extern const unsigned long g_10048fc0[];
extern const unsigned long g_100491a0[];

void TTerrainShaderHAL::CreateShaders()
{
    TRenderD3DInterface* renderer = GetRenderer();
    if (!IsCreated()) {
        return;
    }
    if (IsHighEndTerrain()) {
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreateVertexShader(SHADERDECL, g_100422c0, &m_dwVertexShader, 0),
                                        "Failure to create the vertex shader!");
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10042b00, &m_dwPixelShader),
                                        "Failure to create the pixel shader!");
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10042c60, &m_unk80),
                                        "Failure to create the pixel shader!");
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreateVertexShader(SHADERDECL, g_10043ca0, &m_unk64, 0),
                                        "Failure to create the terrain texture vertex shader!");
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10043ee0, &m_unk6C),
                                        "Failure to create the terrain texture pixel shader!");
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreateVertexShader(SKYSHADERDECL, g_10043600, &m_unk78, 0),
                                        "Failure to create the vertex shader!");
        TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10043be0, &m_unk88),
                                        "Failure to create the water pixel shader!");
        if (IsHighEndWater()) {
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreateVertexShader(WATERSHADERDECL, g_100430c0, &m_unk74, 0),
                                            "Failure to create the vertex shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10042dc0, &m_unk84),
                                            "Failure to create the water pixel shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10043000, &m_unk68),
                                            "Failure to create the terrain texture pixel shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreateVertexShader(BUMPVSHADERDECL, g_10048ac0, &m_unk35C, 0),
                                            "Failure to create the water pixel shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10048c00, &m_unk360),
                                            "Failure to create the water pixel shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10048d80, &m_unk368),
                                            "Failure to create the water pixel shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_10048fc0, &m_unk36C),
                                            "Failure to create the water pixel shader!");
            TRenderD3DInterface::TD3DAssert(renderer->GetD3DDevice()->CreatePixelShader(g_100491a0, &m_unk364),
                                            "Failure to create the water pixel shader!");
        }
    }
}

} // namespace Toshi
