// TGrassShaderHAL::SetTerrainScatteringConstantsGrass: the light scattering between the eye and a patch of grass, worked out
// on the CPU for three vertex shader constants (8 to 10), from the sun and the atmosphere of the render context.
#include <math.h>
#include "TNewDelete.h"
#include "TRenderContext.h"
// The render context's sun and atmosphere are read whole here (TEnvironment.h), so the shader header's short
// declarations of them (TAtmosphere.h) are left out.
#define TATMOSPHERE_H
#include "TTerrainShaderD3D.h"
#include "TRenderD3DInterface.h"
#include "TMath.h"

namespace Toshi {

// Also gives the caller the colour that the grass reflects
void TGrassShaderHAL::SetTerrainScatteringConstantsGrass(TVector3& eye, TVector3& point, float* reflectance)
{
    TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
    IDirect3DDevice8* device = renderer->GetD3DDevice();
    TRenderContext* context = renderer->GetCurrentRenderContext();
    TSun& sun = context->GetSun();
    TAtmosphere& atmosphere = context->GetAtmosphere();
    TVector4 sunColour;
    sun.GetColorAndIntensity(sunColour);
    static float s_fOneOverLog2 = 1.0f / TMath::Log(2.0f);

    // The direction to the point and its distance; the same vector then holds the extinction of each channel
    TVector4 terms;
    terms.x = point.x - eye.x;
    terms.y = point.y - eye.y;
    terms.z = point.z - eye.z;
    float distance = (float)sqrt(TVector4::DotProduct3(terms, terms));
    terms.w = 1.0f / distance;
    terms.x *= terms.w;
    terms.y *= terms.w;
    terms.z *= terms.w;
    terms.w *= terms.w;
    TVector4 sunDirection(sun.m_vDirection.x, sun.m_vDirection.y, sun.m_vDirection.z, 1.0f);
    float cosTheta = TVector4::DotProduct3(terms, sunDirection);
    float zero = 0.0f;
    cosTheta = TMath::Max(zero, cosTheta);
    float phase = cosTheta * cosTheta + 1.0f;

    const TVector4& beta = atmosphere.GetVSC_BETA_1_PLUS_2();
    terms.x = beta.x * distance;
    terms.y = beta.y * distance;
    terms.z = beta.z * distance;
    terms.w = beta.w * distance;
    terms.x *= s_fOneOverLog2;
    terms.y *= s_fOneOverLog2;
    terms.z *= s_fOneOverLog2;
    terms.w *= s_fOneOverLog2;
    terms.x = 1.0f / (terms.x * terms.x * 0.5f + 1.0f + terms.x);
    terms.y = 1.0f / (terms.y * terms.y * 0.5f + 1.0f + terms.y);
    terms.z = 1.0f / (terms.z * terms.z * 0.5f + 1.0f + terms.z);
    TVector4 extinction(0.138f * terms.x, 0.113f * terms.y, 0.08f * terms.z, 1.0f * terms.w);

    // Henyey-Greenstein phase of the sun
    const TVector4& hg = atmosphere.GetVSC_HG();
    float hgFactor = 1.0f / (float)sqrt(cosTheta * hg.z + hg.y);
    float hgPhase = hgFactor * hgFactor * hgFactor * hg.x;

    const TVector4& betaDash1 = atmosphere.GetVSC_BETA_DASH_1();
    TVector4 inscatter;
    inscatter.x = betaDash1.x * phase;
    inscatter.y = betaDash1.y * phase;
    inscatter.z = betaDash1.z * phase;
    inscatter.w = betaDash1.w * phase;
    const TVector4& betaDash2 = atmosphere.GetVSC_BETA_DASH_2();
    inscatter.x += betaDash2.x * hgPhase;
    inscatter.y += betaDash2.y * hgPhase;
    inscatter.z += betaDash2.z * hgPhase;
    inscatter.w += betaDash2.w * hgPhase;
    inscatter.x *= 1.0f - terms.x;
    inscatter.y *= 1.0f - terms.y;
    inscatter.z *= 1.0f - terms.z;
    inscatter.w *= 1.0f - terms.w;
    const TVector4& oneOverBeta = atmosphere.GetVSC_ONE_OVER_BETA_1_PLUS_2();
    inscatter.x *= oneOverBeta.x;
    inscatter.y *= oneOverBeta.y;
    inscatter.z *= oneOverBeta.z;
    inscatter.w *= oneOverBeta.w;
    inscatter.x *= atmosphere.GetAtmInscatteringMult();
    inscatter.y *= atmosphere.GetAtmInscatteringMult();
    inscatter.z *= atmosphere.GetAtmInscatteringMult();
    inscatter.w *= atmosphere.GetAtmInscatteringMult();
    inscatter.x *= sunColour.x;
    inscatter.y *= sunColour.y;
    inscatter.z *= sunColour.z;
    inscatter.w *= sunColour.w;
    inscatter.Multiply(sunColour.w);
    extinction.Multiply(atmosphere.GetAtmExtinctionMult());
    extinction.Multiply(sunColour);
    extinction.Multiply(sunColour.w);
    extinction.w = atmosphere.GetAtmExtinctionMult();
    device->SetVertexShaderConstant(8, &inscatter, 1);

    float farClip = context->m_aViewPlanes[5].GetD();
    float nearDistance = atmosphere.GetNear() * farClip;
    TVector4 range(nearDistance, 1.0f / (atmosphere.GetFar() * farClip - nearDistance), 1.0f, 0.0f);
    device->SetVertexShaderConstant(10, &range, 1);
    TVector4 negativeRange(-range.x, range.y, 1.0f, 0.0f);
    device->SetVertexShaderConstant(9, &negativeRange, 1);
    reflectance[0] = extinction.x;
    reflectance[1] = extinction.y;
    reflectance[2] = extinction.z;
}

} // namespace Toshi
