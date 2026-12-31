// TSkinMeshHAL::Render: puts the mesh into the order table of its material, with the lights and the skeleton of the moment.
// Apart from TSkinMesh::Render, which it calls out of line (TU-split rule, MATCHING_NOTES).
#include "TSkinShaderD3D.h"
#include "TNewDelete.h"
#include "TRegMaterial.h"
#include "TRenderContext.h"
#include "TRenderD3DInterface.h"
#include "TRenderPacket.h"

namespace Toshi {

bool g_bRenderSkinMeshes = true;                                        // name: guess (0xd210)
TMatrix44 g_oSkinWorldViewMatrix;                                       // name: guess (0xdf00)

bool TSkinMeshHAL::Render()
{
    if (!g_bRenderSkinMeshes)
    {
        return true;
    }
    if (!TSkinMesh::Render())
    {
        return false;
    }
    if (TResource::GetRenderer()->GetCurrentRenderContext()->GetSkeletonInstance() != 0)
    {
        float alphaFade = static_cast<TSkinShaderHAL*>(m_pShader)->GetAlphaFade();
        TRenderContext* context = TResource::GetRenderer()->GetCurrentRenderContext();
        TMaterial* material;
        if (static_cast<TSkinShaderHAL*>(m_pShader)->IsAlphaBlendMaterial() && static_cast<TSkinShaderHAL*>(m_pShader)->GetAlphaFade() < 1.0f)
        {
            material = static_cast<TSkinMaterialHAL*>(m_pMaterial)->m_pAlphaMaterial;
        }
        else
        {
            material = m_pMaterial;
        }
        TRenderPacket* packet = material->GetRegMaterial()->AddRenderPacket(this);
        packet->SetModelViewMatrix(context->GetModelViewMatrix());
        packet->SetSkeletonInstance(context->GetSkeletonInstance());

        // The first light only
        TMatrix44 lightColour = TResource::GetRenderer()->GetLightColourMatrix();
        TMatrix44 lightDirection = TResource::GetRenderer()->GetLightDirectionMatrix();
        TVector3 diffuse(lightColour.m_f11, lightColour.m_f12, lightColour.m_f13);
        TVector3 direction(lightDirection.m_f11, lightDirection.m_f12, lightDirection.m_f13);
        const TVector4& ambientColour = context->GetAmbientColour();
        TVector3 ambient(ambientColour.x, ambientColour.y, ambientColour.z);
        packet->SetAmbient(ambient);
        packet->SetDiffuse(diffuse);
        packet->SetLightDir(direction);
        packet->SetAlphaFade(alphaFade);
        packet->SetTextureFade(static_cast<TSkinShaderHAL*>(m_pShader)->GetTextureFade());
        g_oSkinWorldViewMatrix = context->GetWorldViewMatrix();
    }
    return true;
}

} // namespace Toshi
