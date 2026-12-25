// Z:\Projects\SimJP\Source\world\ASimJPPrevTerrain.cpp - the new-game preview terrain.
// Not written yet: ComputeStrataBuffer, ComputeShadowBuffer.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPPrevTerrain.h"
#include "TNewDelete.h"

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

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASimJPPrevTerrain)
