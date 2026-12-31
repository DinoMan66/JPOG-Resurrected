// TTerrainShaderHAL: rain drops and wind on the water, drawn into the picture of its heights.
#define TTERRAINSHADERD3D_EXPORTS
#include <stdlib.h>
#include "TTerrainShaderD3D.h"
#include "d3dx8min.h"

namespace Toshi {

// Draws the drops that AddDroplet collected; x and y are the place (0 to 1), z is the size.
void TTerrainShaderHAL::DrawDroplets()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    device->SetPixelShader(0);
    device->SetTexture(0, m_pDropletTexture);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(168), 2);            // COLORWRITEENABLE: the water's height is in the green channel
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 1);             // ALPHABLENDENABLE
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(19), 2);             // SRCBLEND
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(20), 2);             // DESTBLEND
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 2);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 2);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 3);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
    device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(28), 0);             // FOGENABLE

    // Each one is the square of the normal map, moved to its place and made smaller.
    D3DXVECTOR3 eye(0.0f, 0.0f, -5.0f);
    D3DXVECTOR3 up(0.0f, 1.0f, 0.0f);
    D3DXMATRIX projection;
    D3DXMatrixOrthoLH(&projection, 2.0f, 2.0f, 0.2f, 20.0f);
    for (int i = 0; i < m_oDroplets.Count(); i++) {
        float size = m_oDroplets[i].z;
        D3DXVECTOR3 at((m_oDroplets[i].x - 0.5f) * 2.0f, (m_oDroplets[i].y - 0.5f) * 2.0f, 0.0f);
        D3DXMATRIX view;
        D3DXMATRIX viewProjection;
        D3DXMATRIX scaling;
        D3DXMATRIX constants;
        D3DXMatrixLookAtLH(&view, &eye, &at, &up);
        D3DXMatrixMultiply(&viewProjection, &view, &projection);
        D3DXMatrixScaling(&scaling, size, size, 1.0f);
        D3DXMatrixMultiply(&constants, &scaling, &viewProjection);
        D3DXMatrixTranspose(&constants, &constants);
        device->SetVertexShaderConstant(2, &constants, 4);
        device->DrawPrimitive(6, 0, 2);                                         // TRIANGLEFAN
    }
    device->SetVertexShaderConstant(2, m_afUnk3C4, 4);
    m_oDroplets.Clear();
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(168), 15);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 0);
}

// Draws the waves that AddNoise collected, most of the time higher than the water and sometimes lower.
void TTerrainShaderHAL::DrawNoise()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    device->SetPixelShader(m_unk68);
    device->SetTexture(0, m_pNoiseTexture);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(168), 2);            // COLORWRITEENABLE
    unsigned long blendOp;
    device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(171), &blendOp);     // BLENDOP
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 1);             // ALPHABLENDENABLE
    if (rand() * (1.0f / RAND_MAX) > 0.7f) {
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(171), 3);        // REVSUBTRACT
    } else {
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(171), 1);        // ADD
    }
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(19), 2);             // SRCBLEND
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(20), 2);             // DESTBLEND
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 2);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 2);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 3);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
    device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(28), 0);             // FOGENABLE

    // Each one is the square of the normal map, moved to its place and made smaller.
    D3DXVECTOR3 eye(0.0f, 0.0f, -5.0f);
    D3DXVECTOR3 up(0.0f, 1.0f, 0.0f);
    D3DXMATRIX projection;
    D3DXMatrixOrthoLH(&projection, 2.0f, 2.0f, 0.2f, 20.0f);
    for (int i = 0; i < m_oNoise.Count(); i++) {
        float size = m_oNoise[i].z;
        D3DXVECTOR3 at((m_oNoise[i].x - 0.5f) * 2.0f, (m_oNoise[i].y - 0.5f) * 2.0f, 0.0f);
        D3DXMATRIX view;
        D3DXMATRIX viewProjection;
        D3DXMATRIX scaling;
        D3DXMATRIX constants;
        D3DXMatrixLookAtLH(&view, &eye, &at, &up);
        D3DXMatrixMultiply(&viewProjection, &view, &projection);
        D3DXMatrixScaling(&scaling, size, size, 1.0f);
        D3DXMatrixMultiply(&constants, &scaling, &viewProjection);
        D3DXMatrixTranspose(&constants, &constants);
        device->SetVertexShaderConstant(2, &constants, 4);
        device->DrawPrimitive(6, 0, 2);                                         // TRIANGLEFAN
    }
    device->SetVertexShaderConstant(2, m_afUnk3C4, 4);
    m_oNoise.Clear();
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(168), 15);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 0);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(171), blendOp);
}

} // namespace Toshi
