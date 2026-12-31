// Z:\Projects\SimJP\Source\world\ASimJPPrevTerrain.cpp - the new-game preview terrain.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPPrevTerrain.h"
#include "TNewDelete.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS(ASimJPPrevTerrain, ASimJPTerrain)

// the preview's own generation and strata settings
ASimJPPrevTerrain::ASimJPPrevTerrain()
{
    m_unk678 = 0.3f;
    m_unk684 = 0.0f;
    m_unk68C = 0.0f;
    m_unk690 = 0.06f;
    m_unk69C = 0.115f;
    m_unk6AC = 0.26f;
    m_fDeepWaterHeight = 0.0f;
    m_unk66C = 0.68f;
    m_fHillsHeight = 0.3f;
    m_unk67C = 27.5f;
    m_unk680 = 32.5f;
    m_unk688 = 0.00043100002f;   // one step above the nearest float to 0.000431
    m_unk698 = 0.00073300005f;   // one step above the nearest float to 0.000733
    m_unk6A8 = 0.1f * (1.0f / 255.0f);
}

// the preview has no grass
unsigned int ASimJPPrevTerrain::ComputeGrassMask(Toshi::TTerrainSection*)
{
    return 0;
}

ASimJPPrevTerrain::~ASimJPPrevTerrain()
{
}

void ASimJPPrevTerrain::Create(unsigned int sizeX, unsigned int sizeZ, Toshi::TRenderInterface* pRenderer,
                               const char* pName)
{
    ASimJPTerrain::Create(sizeX, sizeZ, pRenderer, pName);
    LoadTerrainTextures();
}

// The light on the preview's 17 x 17 samples, at full detail: the slope against the sun, then the flatness
// above m_unk6C4 (brighter where the noise is low) or the depth of the water below it.
void ASimJPPrevTerrain::ComputeShadowBuffer(Toshi::TShadowFieldBuffer& buffer, unsigned int sectionX, unsigned int sectionZ,
                                            unsigned int, unsigned int)
{
    CacheSectionHeights(sectionX, sectionZ);
    unsigned char* noise = m_oNoiseTexture.GetSectionTexture(sectionX + 13, sectionZ + 5);
    int index = 0;
    for (unsigned int z = 1; z < 18; z++)
    {
        for (unsigned int x = 1; x < 18; x++)
        {
            float* row = m_pHeightCache + m_uiHeightCacheWidth * z;
            float sample = row[x];
            float right = sample - row[x + 1];
            float left = sample - row[x - 1];
            float slopeZ = row[x - m_uiHeightCacheWidth] - row[x + m_uiHeightCacheWidth];
            // the sum of the normals of the triangles on both sides of the sample
            Toshi::TVector3 normal(2.0f * right - 2.0f * left, -4.0f, 2.0f * slopeZ);
            normal.Normalise();
            float light = Toshi::TVector3::DotProduct(normal, s_vSunlight);
            if (light < 0.0f)
            {
                light = 0.0f;
            }
            buffer.m_aucShadow[index] = (unsigned char)(light * light * light * 255.0f);
            if (sample >= m_unk6C4)
            {
                unsigned char flatness = (unsigned char)(normal.y * normal.y * normal.y * normal.y * 255.0f);
                if (*noise < 100)
                {
                    flatness += *noise * 2 + 56;
                }
                buffer.m_aucShadow2[index] = flatness;
            }
            else if (sample <= 0.0f)
            {
                buffer.m_aucShadow2[index] = 0;
            }
            else
            {
                static float s_fDepthScale = 255.0f / m_unk6C4;
                buffer.m_aucShadow2[index] = (unsigned char)(s_fDepthScale * sample);
            }
            index++;
            noise++;
        }
    }
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASimJPPrevTerrain)

// The preview's strata of a section's 17 x 17 samples: sand under the deep water height, one colour up to the hills,
// the noise texture on the hills and a finer noise blended in on the mountains. Every value is kept in 0..1 and the
// strata below 254.
void ASimJPPrevTerrain::ComputeStrataBuffer(Toshi::TStrataFieldBuffer& buffer, unsigned int sectionX, unsigned int sectionZ,
                                            unsigned int, unsigned int)
{
    CacheSectionHeights(sectionX, sectionZ);
    float mountainScale = 1.0f / m_unk680;
    unsigned char* noise = m_oNoiseTexture.GetSectionTexture(sectionX, sectionZ);
    int index = 0;
    for (unsigned int z = 0; z < 17; z++)
    {
        int height = (z + 1) * m_uiHeightCacheWidth;
        for (unsigned int x = 0; x < 34; x += 2)
        {
            float sample = m_pHeightCache[height];
            if (sample < m_fDeepWaterHeight)
            {
                float value = *noise * m_unk688 + m_unk68C;
                Toshi::TMath::Clip(value, 0.0f, 1.0f);
                buffer.m_aucStrata[index] = (unsigned char)(value * 255.0f);
            }
            else
            {
                if (sample < m_fHillsHeight)
                {
                    float value = m_unk690;
                    Toshi::TMath::Clip(value, 0.0f, 1.0f);
                    buffer.m_aucStrata[index] = (unsigned char)(value * 255.0f);
                }
                else if (sample > m_unk67C)
                {
                    Toshi::TMath::Clip(m_unk6A8, 0.0f, 1.0f);
                    Toshi::TMath::Clip(m_unk6AC, 0.0f, 1.0f);
                    float blend = (sample - m_unk67C) * mountainScale;
                    float value;
                    if (blend < 1.0f)
                    {
                        unsigned char fine = m_oNoiseTexture.GetCurSectionTextureValue(sectionX * 2, sectionZ * 2, x, z * 2);
                        value = (*noise * m_unk698 + m_unk69C) * (1.0f - blend) + (fine * m_unk6A8 + m_unk6AC) * blend;
                    }
                    else
                    {
                        unsigned char fine = m_oNoiseTexture.GetCurSectionTextureValue(sectionX * 2, sectionZ * 2, x, z * 2);
                        value = fine * m_unk6A8 + m_unk6AC;
                    }
                    if (value > 1.0f)
                    {
                        value = 1.0f;
                    }
                    Toshi::TMath::Clip(value, 0.0f, 1.0f);
                    buffer.m_aucStrata[index] = (unsigned char)(value * 255.0f);
                }
                else
                {
                    Toshi::TMath::Clip(m_unk698, 0.0f, 1.0f);
                    Toshi::TMath::Clip(m_unk69C, 0.0f, 1.0f);
                    float value = *noise * m_unk698 + m_unk69C;
                    m_unk66C = 1.0f;
                    if (sample < m_unk66C)
                    {
                        value = m_unk66C * sample * value;
                        if (value < m_unk690)
                        {
                            value = m_unk690;
                        }
                    }
                    Toshi::TMath::Clip(value, 0.0f, 1.0f);
                    buffer.m_aucStrata[index] = (unsigned char)(value * 255.0f);
                }
                unsigned char limit = 0xFD;
                buffer.m_aucStrata[index] = Toshi::TMath::Min(buffer.m_aucStrata[index], limit);
            }
            index++;
            height++;
            noise++;
        }
    }
}
