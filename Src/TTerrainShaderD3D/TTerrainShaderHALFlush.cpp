// TTerrainShaderHAL: drawing everything that waits in the order table.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"

extern "C" __declspec(dllimport) bool __stdcall TRenderInterface_GetFlushShaderSorted();

namespace Toshi {

extern bool g_1004af10;             // everything is drawn into the environment map
extern bool g_1004af14;
extern TVector2 g_1004aef8;         // names unknown; three directions, each used with the one at right angles to it
extern TVector2 g_1004af00;
extern TVector2 g_1004af08;

// Sets two vertex shader constants, a direction and the one at right angles to it.
// name: guess (inlined three times in Flush)
static inline void SetDirectionConstants(IDirect3DDevice8* device, unsigned long index, TVector4* constants, const TVector2& direction)
{
    constants[0].Set(direction.x, direction.y, 0.0f, 0.0f);
    constants[1].Set(direction.y, -direction.x, 0.0f, 0.0f);
    device->SetVertexShaderConstant(index, constants, 2);
}

void TTerrainShaderHAL::Flush()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (!TRenderInterface_GetFlushShaderSorted() && GetOrderTable()->GetNumRendPackets() > 0) {
        RenderSky();
        if (IsHighEndTerrain()) {
            device->SetTexture(0, m_apUnk1F4[0]);
            device->SetTexture(1, m_apUnk1F4[1]);
            device->SetTexture(2, m_apUnk1F4[2]);

            TVector4 constants[2];
            constants[0].Set(m_oSecondLightColour.x, m_oSecondLightColour.y, m_oSecondLightColour.z, 0.0f);
            constants[1].Set(m_oLightColour.x, m_oLightColour.y, m_oLightColour.z, m_fGrassModulateScale);
            device->SetVertexShaderConstant(6, constants, 2);
            SetDirectionConstants(device, 8, constants, g_1004aef8);
            SetDirectionConstants(device, 10, constants, g_1004af00);
            SetDirectionConstants(device, 12, constants, g_1004af08);

            static TVector4 s_oWhite(1.0f, 1.0f, 1.0f, 1.0f);
            device->SetPixelShaderConstant(0, &s_oWhite, 1);
        }
    }

    TRenderD3DInterface::TD3DAssert(device->SetVertexShader(GetVertexShaderHandle()), 0);
    if (!g_1004af10) {
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 1);     // ALPHABLENDENABLE
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(19), 5);     // SRCBLEND
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(20), 6);     // DESTBLEND
        device->SetPixelShader(GetPixelShaderHandle());
    } else {
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(19), 2);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(20), 1);
        device->SetPixelShader(m_unk80);
    }
    g_1004af14 = false;
    GetOrderTable()->Render();
    device->SetPixelShader(0);
    device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
    device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(28), 0);         // FOGENABLE
}

} // namespace Toshi
