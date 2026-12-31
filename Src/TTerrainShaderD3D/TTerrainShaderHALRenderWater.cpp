// TTerrainShaderHAL::RenderWater: the surface of the water, with a normal map and an environment map where the device can do
// it, and otherwise with a series of pictures.
#define TTERRAINSHADERD3D_EXPORTS
#include <math.h>
#include "TTerrainShaderD3D.h"
#include "TKernelInterface.h"
#include "TRenderContextD3D.h"
#include "TRenderD3DInterface.h"
#include "TScheduler.h"
#include "d3dx8min.h"

extern "C" HRESULT __stdcall D3DXCreateTextureFromFileA(IDirect3DDevice8* device, const char* fileName, IDirect3DTexture8** texture);

namespace Toshi {

extern bool g_1004af10;                     // everything is drawn into the environment map
extern bool g_1004af14;                     // set once terrain has been drawn (TTerrainMaterialHAL::PreRender)
extern float g_1004221c;                    // how far the normal map moves the reflection
extern float g_10042220[4];                 // constants 8, 11, 10 and 12 of the vertex shader
extern float g_10042230[4];
extern float g_10042240[4];
extern float g_1014c2d4[4];
extern unsigned int g_10042250;             // whether the simple water has fog
extern TMatrix44 g_1014c200;                // from the view to the world
extern TMatrix44 g_1014c240;                // from the world to the view
extern int g_1014c2c4;                      // the picture of the simple water that is shown
extern bool g_1014c2c8;                     // whether the texture of the sky is loaded
extern IDirect3DTexture8* g_1014c2cc;
extern int g_1014c2d0;
extern float g_1014c2e4;                    // grows with every frame
extern unsigned int g_1014c2e8;

// A float as the number that SetTextureStageState takes
static inline DWORD FloatToDWORD(float value)
{
    return *reinterpret_cast<DWORD*>(&value);
}

void TTerrainShaderHAL::RenderWater()
{
    if (!g_1004af14 || g_1004af10 == true) {
        return;
    }
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (IsHighEndWater()) {
        if (!g_1014c2c8) {
            D3DXCreateTextureFromFileA(device, ".\\Data\\Terrain\\sky2.dds", &g_1014c2cc);
            g_1014c2d0 = 0;
            g_1014c2c8 = true;
        }

        // One step of the simulation, with the states that it needs
        DWORD wrap0;
        DWORD wrap1;
        DWORD wrap2;
        DWORD wrap3;
        DWORD cullMode;
        DWORD fogEnable;
        DWORD ditherEnable;
        DWORD alphaTestEnable;
        DWORD specularEnable;
        DWORD stencilEnable;
        DWORD lighting;
        DWORD colourVertex;
        DWORD zEnable;
        DWORD zWriteEnable;
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(128), &wrap0);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(129), &wrap1);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(130), &wrap2);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(131), &wrap3);
        device->GetRenderState(D3DRS_CULLMODE, &cullMode);
        device->GetRenderState(D3DRS_FOGENABLE, &fogEnable);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(26), &ditherEnable);
        device->GetRenderState(D3DRS_ALPHATESTENABLE, &alphaTestEnable);
        device->GetRenderState(D3DRS_SPECULARENABLE, &specularEnable);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(52), &stencilEnable);
        device->GetRenderState(D3DRS_LIGHTING, &lighting);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(141), &colourVertex);
        device->GetRenderState(D3DRS_ZENABLE, &zEnable);
        device->GetRenderState(D3DRS_ZWRITEENABLE, &zWriteEnable);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(128), 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(129), 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(130), 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(131), 0);
        device->SetRenderState(D3DRS_CULLMODE, 1);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
        device->SetRenderState(D3DRS_ZENABLE, 0);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        device->SetRenderState(D3DRS_FOGENABLE, 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(26), 0);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
        device->SetRenderState(D3DRS_SRCBLEND, 2);
        device->SetRenderState(D3DRS_DESTBLEND, 1);
        device->SetRenderState(D3DRS_SPECULARENABLE, 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(52), 0);
        device->SetRenderState(D3DRS_LIGHTING, 0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), 0);
        CreateUVOffsets(m_unk554, m_unk558);
        DoSingleTimeStep_Optimized();
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(128), wrap0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(129), wrap1);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(130), wrap2);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(131), wrap3);
        device->SetRenderState(D3DRS_CULLMODE, cullMode);
        device->SetRenderState(D3DRS_FOGENABLE, fogEnable);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(26), ditherEnable);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, alphaTestEnable);
        device->SetRenderState(D3DRS_SPECULARENABLE, specularEnable);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(52), stencilEnable);
        device->SetRenderState(D3DRS_LIGHTING, lighting);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), colourVertex);
        device->SetRenderState(D3DRS_ZENABLE, zEnable);
        device->SetRenderState(D3DRS_ZWRITEENABLE, zWriteEnable);
        TRenderD3DInterface::TD3DAssert(device->SetPixelShader(0), 0);

        TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetRenderer()->GetCurrentRenderContext());
        int numVertices = m_iNumWaterVertices;
        int numTriangles = m_iNumWaterIndices - 2;
        device->SetVertexShader(m_unk74);
        device->SetPixelShader(m_unk84);
        TMatrix44 modelView = context->m_oModelViewMatrix;
        TMatrix44 projection = context->GetViewProjectionMatrix();
        // From the screen (-1 to 1) to the environment map (0 to 1)
        TMatrix44 screenToTexture(0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.5f, 0.0f, 1.0f);
        screenToTexture.Multiply(projection);
        D3DXMATRIX constants;
        D3DXMatrixMultiply(&constants, reinterpret_cast<D3DXMATRIX*>(&modelView), reinterpret_cast<D3DXMATRIX*>(&screenToTexture));
        D3DXMatrixTranspose(&constants, &constants);
        HRESULT result = device->SetVertexShaderConstant(4, &constants, 4);
        D3DXMatrixMultiply(&constants, reinterpret_cast<D3DXMATRIX*>(&modelView), reinterpret_cast<D3DXMATRIX*>(&projection));
        D3DXMatrixTranspose(&constants, &constants);
        TVector4 eye(g_1014c200.m_f41, g_1014c200.m_f42, g_1014c200.m_f43, 0.0f);
        device->SetVertexShaderConstant(9, &eye, 1);
        device->SetVertexShaderConstant(10, g_10042240, 1);
        device->SetVertexShaderConstant(11, g_10042230, 1);
        device->SetVertexShaderConstant(12, g_1014c2d4, 1);

        // The view without its tilt
        TMatrix44 view = g_1014c240;
        view.m_f12 = 0.0f;
        view.m_f32 = 0.0f;
        view.AsBasisVector3(0).Normalise();
        view.AsBasisVector3(2).Normalise();
        view.m_f21 = 0.0f;
        view.m_f22 = 1.0f;
        view.m_f23 = 0.0f;
        view.Invert();
        device->SetVertexShaderConstant(13, &view, 4);
        TRenderD3DInterface::TD3DAssert(result, "Failure to set matrix constant for terrain vertex shader!\n");
        device->SetVertexShaderConstant(0, &constants, 4);
        device->SetVertexShaderConstant(8, g_10042220, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 2);
        device->SetRenderState(D3DRS_DESTBLEND, 1);
        TRenderD3DInterface::TD3DAssert(device->SetStreamSource(0, m_apWaterVertexBuffers[1], 8), 0);
        device->SetIndices(m_pWaterIndexBuffer, 0);

        g_1014c2e4 += 0.01f;
        float angle = g_1014c2e4 * 9.0f;
        float bump[4];
        bump[0] = g_1004221c * static_cast<float>(cos(angle));
        bump[1] = g_1004221c * static_cast<float>(sin(angle));
        bump[2] = -g_1004221c * static_cast<float>(sin(angle));
        bump[3] = g_1004221c * static_cast<float>(cos(angle));
        device->SetTexture(0, m_apEnvMapTextures[3]);
        device->SetTexture(2, m_apEnvMapTextures[m_unk354]);
        DWORD addressU;
        DWORD addressV;
        device->GetTextureStageState(2, D3DTSS_ADDRESSU, &addressU);
        device->GetTextureStageState(2, D3DTSS_ADDRESSV, &addressV);
        device->SetTextureStageState(2, D3DTSS_ADDRESSU, m_unk370);
        device->SetTextureStageState(2, D3DTSS_ADDRESSV, m_unk370);
        device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(7), FloatToDWORD(bump[0]));     // BUMPENVMAT00 to 11
        device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(8), FloatToDWORD(bump[2]));
        device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(9), FloatToDWORD(bump[1]));
        device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(10), FloatToDWORD(bump[3]));
        DWORD colourOp;
        device->GetTextureStageState(0, D3DTSS_COLOROP, &colourOp);
        device->SetTextureStageState(0, D3DTSS_COLOROP, 2);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, 1);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, 2);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, 1);
        device->SetTextureStageState(1, D3DTSS_COLORARG1, 2);
        device->SetTextureStageState(1, D3DTSS_COLOROP, 2);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, 4);
        device->SetTextureStageState(1, D3DTSS_ALPHAARG1, 1);
        device->SetTextureStageState(1, D3DTSS_ALPHAARG1, 2);
        device->SetTextureStageState(2, D3DTSS_COLORARG1, 2);
        device->SetTextureStageState(2, D3DTSS_COLOROP, 2);
        device->SetTextureStageState(2, D3DTSS_ALPHAOP, 4);
        device->SetTextureStageState(2, D3DTSS_ALPHAARG1, 1);
        device->SetTextureStageState(2, D3DTSS_ALPHAARG1, 2);
        device->SetTextureStageState(3, D3DTSS_COLOROP, 1);
        device->SetTextureStageState(3, D3DTSS_ALPHAOP, 1);
        DWORD waterCullMode;
        device->GetRenderState(D3DRS_CULLMODE, &waterCullMode);
        device->SetRenderState(D3DRS_CULLMODE, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 5);
        device->SetRenderState(D3DRS_DESTBLEND, 6);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_ZBIAS, g_1014c2e8);
        // The water fades out between a little behind the near plane and a little before the far one
        TVector4 fade;
        fade.x = context->m_aViewPlanes[4].GetD() + 25.0f;
        fade.y = context->m_aViewPlanes[5].GetD() - 10.0f;
        fade.z = 1.0f / (fade.y - fade.x);
        fade.w = -fade.x * fade.z;
        device->SetVertexShaderConstant(16, &fade, 1);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
        device->DrawIndexedPrimitive(5, 0, numVertices, 0, numTriangles);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(8), 3);          // FILLMODE
        device->SetRenderState(D3DRS_ZBIAS, 0);
        device->SetTextureStageState(0, D3DTSS_COLOROP, colourOp);
        device->SetRenderState(D3DRS_CULLMODE, waterCullMode);
        device->SetRenderState(D3DRS_SRCBLEND, 2);
        device->SetRenderState(D3DRS_DESTBLEND, 1);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetPixelShader(0);
        device->SetTextureStageState(1, D3DTSS_COLOROP, 1);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, 1);
        device->SetTextureStageState(2, D3DTSS_ADDRESSU, addressU);
        device->SetTextureStageState(2, D3DTSS_ADDRESSV, addressV);
    } else {
        TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetRenderer()->GetCurrentRenderContext());
        int numVertices = m_iNumWaterVertices;
        int numTriangles = m_iNumWaterIndices - 2;
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;

        // The water moves along with the camera, in steps of the size of the picture
        TMatrix44 modelView = context->m_oModelViewMatrix;
        modelView.InvertOrthogonal();
        modelView.m_f41 = static_cast<float>(fmod(modelView.m_f41, 35.0));
        modelView.m_f43 = static_cast<float>(fmod(modelView.m_f43, 35.0));
        modelView.InvertOrthogonal();
        device->SetTransform(D3DTS_VIEW, reinterpret_cast<const D3DMATRIX*>(&s_oIdentity));
        device->SetTransform(D3DTS_PROJECTION, reinterpret_cast<const D3DMATRIX*>(&context->GetViewProjectionMatrix()));
        device->SetTransform(D3DTS_WORLD, reinterpret_cast<const D3DMATRIX*>(&modelView));
        device->SetTexture(0, m_apLowEndWaterTextures[g_1014c2c4]);
        m_unk5AC += GetRenderer()->GetKernelInterface()->GetScheduler()->GetCurrentTimeDelta();
        int numFrames = static_cast<int>(m_unk5AC * m_unk5B4);
        if (numFrames > 0) {
            g_1014c2c4 = (g_1014c2c4 + numFrames) & 31;
            m_unk5AC -= numFrames * m_unk5B0;
        }
        device->SetIndices(m_pWaterIndexBuffer, 0);
        device->SetVertexShader(0x142);
        device->SetStreamSource(0, m_apWaterVertexBuffers[1], 24);
        device->SetTextureStageState(0, D3DTSS_COLOROP, 4);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, 1);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, 4);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, 2);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, 1);
        device->SetTextureStageState(1, D3DTSS_COLOROP, 1);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 5);
        device->SetRenderState(D3DRS_DESTBLEND, 6);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_CULLMODE, 1);
        device->SetRenderState(D3DRS_LIGHTING, 0);
        device->SetRenderState(D3DRS_FOGENABLE, g_10042250);
        device->SetRenderState(D3DRS_FOGCOLOR, m_uiFogColour);
        device->SetRenderState(D3DRS_FOGVERTEXMODE, 3);
        float fogStart = context->m_fFogDistanceStart;
        float fogEnd = context->m_fFogDistanceEnd;
        device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&fogStart));
        device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&fogEnd));
        device->SetPixelShader(0);
        device->DrawIndexedPrimitive(5, 0, numVertices, 0, numTriangles);
        device->SetRenderState(D3DRS_FOGENABLE, 0);
    }
    device->SetPixelShader(0);
    device->SetTextureStageState(1, D3DTSS_COLOROP, 1);
    device->SetTextureStageState(1, D3DTSS_ALPHAOP, 1);
    device->SetRenderState(D3DRS_FOGENABLE, 0);
}

} // namespace Toshi
