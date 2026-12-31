// TTerrainShaderHAL: the vertex shader constants of the light scattering on the terrain.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TMath.h"
#include "TRenderContext.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

extern bool g_1004af10;         // everything is drawn into the environment map

// The sun and the atmosphere of the current render context; while the environment map is drawn the sun is
// mirrored in y. The scattering runs from 0.9 to 0.98 of the far clip distance.
void TTerrainShaderHAL::SetTerrainScatteringConstants(IDirect3DDevice8* device, bool)
{
    TRenderContext* context = GetRenderer()->GetCurrentRenderContext();
    TSun* sun = &context->GetSun();
    TAtmosphere* atmosphere = &context->GetAtmosphere();

    TVector4 sunDirection(sun->m_vDirection.x, sun->m_vDirection.y, sun->m_vDirection.z, 1.0f);
    if (g_1004af10)
    {
        sunDirection.y = -sun->m_vDirection.y;
    }
    device->SetVertexShaderConstant(22, &sunDirection, 1);

    TVector4 reflectance(0.138f, 0.113f, 0.08f, 1.0f);
    device->SetVertexShaderConstant(25, &reflectance, 1);

    TVector4 sunColour = sun->m_vColor;
    sunColour.w = sun->m_fIntensity;
    device->SetVertexShaderConstant(31, &sunColour, 1);

    device->SetVertexShaderConstant(27, &atmosphere->GetVSC_BETA_DASH_1(), 1);
    device->SetVertexShaderConstant(28, &atmosphere->GetVSC_BETA_DASH_2(), 1);
    device->SetVertexShaderConstant(24, &atmosphere->GetVSC_BETA_1_PLUS_2(), 1);
    device->SetVertexShaderConstant(29, &atmosphere->GetVSC_ONE_OVER_BETA_1_PLUS_2(), 1);
    device->SetVertexShaderConstant(26, &atmosphere->GetVSC_HG(), 1);

    static TVector4 s_oConstants(1.0f, 1.0f / TMath::Log(2.0f), 0.0f, 0.08f);
    device->SetVertexShaderConstant(23, &s_oConstants, 1);

    TVector4 multipliers(atmosphere->GetAtmExtinctionMult(), atmosphere->GetAtmInscatteringMult(), 1.0f, 0.0f);
    device->SetVertexShaderConstant(30, &multipliers, 1);

    float farClip = context->m_aViewPlanes[5].GetD();
    float nearDistance = atmosphere->GetNear() * farClip;
    float farDistance = atmosphere->GetFar() * farClip;
    TVector4 range(nearDistance, 1.0f / (farDistance - nearDistance), 1.0f, 0.0f);
    device->SetVertexShaderConstant(33, &range, 1);

    static TVector4 s_oHalf(1.0f, 0.5f, 0.0f, 0.0f);
    device->SetVertexShaderConstant(34, &s_oHalf, 1);

    float fadeStart = 0.9f * farClip;
    float fadeScale = 1.0f / (0.98f * farClip - fadeStart);
    TVector4 fade(-fadeStart * fadeScale, fadeScale, 1.0f, 0.0f);
    device->SetVertexShaderConstant(36, &fade, 1);

    static TVector4 s_oFadeCurve(-1.4999999f, -0.8333333f, 1.0f, 0.0f);
    device->SetVertexShaderConstant(37, &s_oFadeCurve, 1);
}

} // namespace Toshi
