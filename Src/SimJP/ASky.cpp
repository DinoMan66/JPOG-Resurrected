// ASky: the sky dome and its clouds.
#include "ASky.h"
#include "TNewDelete.h"
#include "AGameController.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TRenderInterface.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "TTerrainShader.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASky)

void ASky::ReadValsFromFile()
{
}

float ASky::GetSkyRadius() const
{
    return m_fSkyRadius;
}

ACloudParticles* ASky::GetClouds()
{
    return m_pClouds;
}

const Toshi::TVector3& ASky::GetBackTopColour()
{
    return m_oBackTopColour;
}

const Toshi::TVector3& ASky::GetBackBotColour()
{
    return m_oBackBotColour;
}

const Toshi::TVector3& ASky::GetFrontTopColour()
{
    return m_oFrontTopColour;
}

const Toshi::TVector3& ASky::GetFrontBotColour()
{
    return m_oFrontBotColour;
}

void ASky::Destroy()
{
    if (m_pClouds)
    {
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(m_pClouds);
        m_pClouds = 0;
    }
}

void ASky::DestroyAllMeshes()
{
    for (unsigned int i = 0; i < m_uiNumMeshes; i++)
    {
        if (m_ppMeshes[i])
        {
            m_ppMeshes[i]->DestroyResource();
            m_ppMeshes[i] = 0;
        }
    }
}

void ASky::CreateStreamingMeshes()
{
    Toshi::TManagedPtr<Toshi::TRenderInterface> renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8));
}

// The simple terrain shader needs the colours of the sky
void ASky::RenderStreamingMeshes(const Toshi::TVector3& frontBottom, const Toshi::TVector3& frontTop, const Toshi::TVector3& backBottom,
                                 const Toshi::TVector3& backTop, int count, float alpha)
{
    Toshi::TTerrainShader* shader = AParkManager::GetTerrain()->GetTerrainShader();
    if (!shader->IsHighEndTerrain())
    {
        shader->SetLowEndSkyCols(frontBottom, frontTop, backTop, backBottom);
    }
}
