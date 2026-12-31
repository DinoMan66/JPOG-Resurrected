// ASimJPTerrain: creation, with the noise that the ground and its texture are made from.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTerrain.h"
#include "ASimJPHeightField.h"
#include "APerlinNoise.h"

APerlinNoise g_100245e0;

void ASimJPTerrain::Create(unsigned int sizeX, unsigned int sizeZ, Toshi::TRenderInterface* pRenderer, const char* pName)
{
    TTerrainInterface::Create(ASimJPHeightField::m_sClass, sizeX, sizeZ, pRenderer, pName);
    static_cast<ASimJPHeightField*>(GetHeightField())->SetTerrain(this);
    m_oNoise.init(m_unk6BC);
    m_oNoise.InitializePerlinNoise(1, 320.0f, 0.2f, 0.0f, 0.0f, sizeX * 16 * 0.0005f, sizeZ * 16 * 0.0005f, 2000.0f, 2000.0f);
    m_oNoiseTexture.InitializeTexture(0xCA0, 1, 60.0f, 0.02f, 0.0f, 0.0f, sizeX * 16 * 0.0005f, sizeZ * 16 * 0.0005f, 2000.0f, 2000.0f);
    g_100245e0.init(m_unk6BC);
}
