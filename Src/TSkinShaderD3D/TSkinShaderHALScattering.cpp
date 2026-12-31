// TSkinShaderHAL::SetTerrainScatteringConstantsSkin: the light scattering between the eye and a skinned model, worked
// out on the CPU for three vertex shader constants (0x5C to 0x5E), from the sun and the atmosphere of the render context.
#include <math.h>
#include "TNewDelete.h"
#include "TRenderContext.h"
// The render context's sun and atmosphere are read whole here (TEnvironment.h), so the shader header's short
// declarations of them (TAtmosphere.h) are left out.
#define TATMOSPHERE_H
#include "TSkinShaderD3D.h"
#include "TRenderD3DInterface.h"
#include "TMath.h"

namespace Toshi {

// The scale of the ground reflectance (0x1000d20c, in the data section). name: guess
float g_fSkinReflectanceScale = 8.1f;

void TSkinShaderHAL::SetTerrainScatteringConstantsSkin(IDirect3DDevice8* device, TVector3& eye, TVector3& point)
{
    TRenderContext* context = GetRenderer()->GetCurrentRenderContext();
    TVector4 reflectance(0.138f, 0.113f, 0.08f, 1.0f);
    reflectance.Multiply(g_fSkinReflectanceScale);
    static float s_fOneOverLog2 = 1.0f / TMath::Log(2.0f);

    TSun& sun = context->GetSun();
    TAtmosphere& atmosphere = context->GetAtmosphere();
    TVector4 sunColour(sun.m_vColor.x, sun.m_vColor.y, sun.m_vColor.z, sun.m_fIntensity);

    // The direction to the point and its distance; the same vector then holds the extinction of each channel
    TVector4 terms;
    terms.x = point.x - eye.x;
    terms.y = point.y - eye.y;
    terms.z = point.z - eye.z;
    float cosTheta;
    float phase;
    float distance = terms.DotProduct3(terms);
    distance = (float)sqrt(distance);
    terms.w = 1.0f / distance;
    terms.x *= terms.w;
    terms.y *= terms.w;
    terms.z *= terms.w;
    terms.w *= terms.w;
    TVector4 sunDirection(sun.m_vDirection.x, sun.m_vDirection.y, sun.m_vDirection.z, 1.0f);
    cosTheta = terms.DotProduct3(sunDirection);
    float zero = 0.0f;
    cosTheta = TMath::Max(zero, cosTheta);
    phase = cosTheta * cosTheta + 1.0f;

    const TVector4& beta = atmosphere.GetVSC_BETA_1_PLUS_2();
    float x = beta.x * distance * s_fOneOverLog2;
    float y = beta.y * distance * s_fOneOverLog2;
    float z = beta.z * distance * s_fOneOverLog2;
    terms.w = beta.w * distance * s_fOneOverLog2;
    terms.x = 1.0f / (x * x * 0.5f + 1.0f + x);
    terms.y = 1.0f / (y * y * 0.5f + 1.0f + y);
    terms.z = 1.0f / (z * z * 0.5f + 1.0f + z);
    TVector4 extinction(0.138f * terms.x, 0.113f * terms.y, 0.08f * terms.z, 1.0f * terms.w);

    // Henyey-Greenstein phase of the sun
    const TVector4& hg = atmosphere.GetVSC_HG();
    float hgFactor = 1.0f / (float)sqrt(cosTheta * hg.z + hg.y);
    float hgPhase = hgFactor * hgFactor * hgFactor * hg.x;

    const TVector4& oneOverBeta = atmosphere.GetVSC_ONE_OVER_BETA_1_PLUS_2();
    const TVector4& betaDash1 = atmosphere.GetVSC_BETA_DASH_1();
    const TVector4& betaDash2 = atmosphere.GetVSC_BETA_DASH_2();
    float inscattering = atmosphere.GetAtmInscatteringMult();
    TVector4 inscatter(oneOverBeta.x * (1.0f - terms.x) * (betaDash2.x * hgPhase + betaDash1.x * phase) * inscattering * sunColour.x,
                       oneOverBeta.y * (1.0f - terms.y) * (betaDash2.y * hgPhase + betaDash1.y * phase) * inscattering * sunColour.y,
                       oneOverBeta.z * (1.0f - terms.z) * (betaDash2.z * hgPhase + betaDash1.z * phase) * inscattering * sunColour.z,
                       oneOverBeta.w * (1.0f - terms.w) * (betaDash2.w * hgPhase + betaDash1.w * phase) * inscattering * sunColour.w);
    inscatter.Multiply(sunColour.w);
    extinction.Multiply(atmosphere.GetAtmExtinctionMult());
    extinction.Multiply(sunColour);
    extinction.Multiply(sunColour.w);
    extinction.w = atmosphere.GetAtmExtinctionMult();
    device->SetVertexShaderConstant(0x5D, &inscatter, 1);

    float farClip = context->m_aViewPlanes[5].GetD();
    float nearDistance = atmosphere.GetNear() * farClip;
    TVector4 range(nearDistance, 1.0f / (atmosphere.GetFar() * farClip - nearDistance), 1.0f, 0.0f);
    device->SetVertexShaderConstant(0x5C, &range, 1);
    device->SetVertexShaderConstant(0x5E, &extinction, 1);
}

} // namespace Toshi
