// TSysShaderHAL: the constants of the vertex shader with light scattering.
#define TSYSSHADERD3D_EXPORTS
#include "TSysShaderD3D.h"
#include "TNewDelete.h"
#include "TMath.h"
#include "TRenderContext.h"
#include "TRenderD3DInterface.h"
#include "TTerrainShader.h"

namespace Toshi {

// The sun and the atmosphere are those of the render context; only the colour of the sun comes from the terrain shader
void TSysShaderHAL::SetVertexShaderScatteringConstants()
{
    IDirect3DDevice8* device = ((TRenderD3DInterface*)m_pRenderer)->GetD3DDevice();
    TRenderContext* context = m_pRenderer->GetCurrentRenderContext();
    TTerrainShader* terrainShader = GetTerrainShader();
    if (terrainShader == 0)
    {
        return;
    }

    TSun* terrainSun = terrainShader->GetSun();
    TVector4 lighting[2];
    // Part by part: the original stores each part as soon as it reads it.
    lighting[0].x = context->GetAmbientColour().x;
    lighting[0].y = context->GetAmbientColour().y;
    lighting[0].z = context->GetAmbientColour().z;
    lighting[0].w = 1.0f;
    lighting[1].x = terrainSun->m_vColor.x;
    lighting[1].y = terrainSun->m_vColor.y;
    lighting[1].z = terrainSun->m_vColor.z;
    lighting[1].w = 1.0f;
    device->SetVertexShaderConstant(6, lighting, 2);

    static TVector4 s_oLightRange(1.0f, -0.4f, 1.0f, 0.0f);
    device->SetVertexShaderConstant(32, &s_oLightRange, 1);

    TSun* sun = &context->GetSun();
    TAtmosphere* atmosphere = &context->GetAtmosphere();
    if (sun != 0 && atmosphere != 0)
    {
        TVector4 sunDirection(sun->m_vDirection.x, sun->m_vDirection.y, sun->m_vDirection.z, 1.0f);
        device->SetVertexShaderConstant(22, &sunDirection, 1);

        TVector4 reflectance(0.138f, 0.113f, 0.08f, 1.0f);
        device->SetVertexShaderConstant(25, &reflectance, 1);

        TVector4 sunColour = sun->m_vColor;
        sunColour.w = sun->m_fIntensity;
        device->SetVertexShaderConstant(31, &sunColour, 1);

        static TVector4 s_oConstants(1.0f, 1.0f / TMath::Log(2.0f), 0.0f, 0.08f);
        device->SetVertexShaderConstant(23, &s_oConstants, 1);

        device->SetVertexShaderConstant(27, &atmosphere->GetVSC_BETA_DASH_1(), 1);
        device->SetVertexShaderConstant(28, &atmosphere->GetVSC_BETA_DASH_2(), 1);
        device->SetVertexShaderConstant(24, &atmosphere->GetVSC_BETA_1_PLUS_2(), 1);
        device->SetVertexShaderConstant(29, &atmosphere->GetVSC_ONE_OVER_BETA_1_PLUS_2(), 1);
        device->SetVertexShaderConstant(26, &atmosphere->GetVSC_HG(), 1);

        TVector4 multipliers(atmosphere->GetAtmExtinctionMult(), atmosphere->GetAtmInscatteringMult(), 0.0f, 0.0f);
        device->SetVertexShaderConstant(30, &multipliers, 1);

        TVector4 up(0.0f, -1.0f, 0.0f, 1.0f);
        device->SetVertexShaderConstant(33, &up, 1);

        float farClip = context->m_aViewPlanes[5].GetD();
        float nearDistance = atmosphere->GetNear() * farClip;
        float farDistance = atmosphere->GetFar() * farClip;
        TVector4 range(nearDistance, 1.0f / (farDistance - nearDistance), 1.0f, 0.0f);
        device->SetVertexShaderConstant(35, &range, 1);

        static TVector4 s_oHalf(1.0f, 0.5f, 0.0f, 0.0f);
        device->SetVertexShaderConstant(36, &s_oHalf, 1);
    }
}

} // namespace Toshi
