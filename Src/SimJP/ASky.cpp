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
#include "TRenderD3DInterface.h"
#include "d3d8min.h"
#include "d3dx8min.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASky)

void ASky::ReadValsFromFile()
{
}

float ASky::GetSkyRadius() const
{
    return m_fSkyRadius;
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

void ASky::CreateStaticMeshes(int count)
{
    Toshi::TManagedPtr<Toshi::TRenderInterface> renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8));
    renderer = 0;
    Toshi::TTerrainShader* shader = AParkManager::GetTerrain()->GetTerrainShader();
    if (!shader->IsHighEndTerrain())
    {
        shader->SetLowEndSkyCols(m_oFrontBotColour, m_oFrontTopColour, m_oBackTopColour, m_oBackBotColour);
    }
    if (shader->IsHighEndTerrain() == true)
    {
        AParkManager::GetTerrain()->GetTerrainShader()->SetSkyBlend(count, count, 0.0f);
    }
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

ASky::~ASky()
{
    DestroyAllMeshes();
    delete m_pUnkD4;
    tfree(m_ppMeshes);
    if (m_pUnkC8)
    {
        tfree(m_pUnkC8);
    }
    Toshi::TTerrainShader* shader = static_cast<Toshi::TTerrainShader*>(
        Toshi::TRenderInterface::GetRenderer()->FindOrphanedResource("SHTERRAIN", 0));
    for (int i = 0; i < 5; i++)
    {
        if (m_apTextures[i])
        {
            // Two kinds of weather can have the same texture
            if ((i != 0 && m_apTextures[i] == m_apTextures[0]) || (i != 1 && m_apTextures[i] == m_apTextures[1]) ||
                (i != 2 && m_apTextures[i] == m_apTextures[2]) || (i != 3 && m_apTextures[i] == m_apTextures[3]) ||
                (i != 4 && m_apTextures[i] == m_apTextures[4]))
            {
                m_apTextures[i] = 0;
            }
            if (m_apTextures[i])
            {
                m_apTextures[i]->Release();
                m_apTextures[i] = 0;
            }
        }
        if (shader)
        {
            shader->SetSkyTex(i, 0);
        }
    }
}

// Loads the skies of the two weathers and drops the others. A texture that is already loaded under the same name is shared.
void ASky::LoadTextures(AWeatherManager::WEATHERTYPE current, AWeatherManager::WEATHERTYPE next)
{
    for (int i = 0; i < 5; i++)
    {
        if (m_apTextures[i])
        {
            if (i != current && !m_apTextures[current] && m_asTextureNames[i].CompareNoCase(m_asTextureNames[current], -1) == 0)
            {
                m_apTextures[current] = m_apTextures[i];
            }
            if (i != next && !m_apTextures[next] && m_asTextureNames[i].CompareNoCase(m_asTextureNames[next], -1) == 0)
            {
                m_apTextures[next] = m_apTextures[i];
            }
        }
    }
    for (int j = 0; j < 5; j++)
    {
        if (j == current || j == next)
        {
            if (!m_apTextures[j])
            {
                g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(0x12));
                D3DXCreateTextureFromFileA(static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer())->GetD3DDevice(),
                    m_asTextureNames[j].GetString(0), &m_apTextures[j]);
            }
            Toshi::TTerrainShader* shader = AParkManager::GetTerrain()->GetTerrainShader();
            if (shader)
            {
                shader->SetSkyTex(j, m_apTextures[j]);
            }
        }
        else if (m_apTextures[j])
        {
            // Two kinds of weather can have the same texture
            if ((j != 0 && m_apTextures[j] == m_apTextures[0]) || (j != 1 && m_apTextures[j] == m_apTextures[1]) ||
                (j != 2 && m_apTextures[j] == m_apTextures[2]) || (j != 3 && m_apTextures[j] == m_apTextures[3]) ||
                (j != 4 && m_apTextures[j] == m_apTextures[4]))
            {
                m_apTextures[j] = 0;
            }
            if (m_apTextures[j])
            {
                m_apTextures[j]->Release();
                m_apTextures[j] = 0;
                Toshi::TTerrainShader* shader = AParkManager::GetTerrain()->GetTerrainShader();
                if (shader)
                {
                    shader->SetSkyTex(j, 0);
                }
            }
        }
    }
}
