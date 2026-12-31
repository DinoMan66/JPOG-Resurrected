// ABINKMoviePlayer::InitializeVideoResource: the textures that a frame is split into.
#include "ABINKMoviePlayer.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "TMemory.h"
#include "TRenderInterface.h"
#include "TSpriteShader.h"
#include "TSystem.h"
#include "TTextureFactory.h"
#include "TTextureResource.h"

extern AApplication g_oTheApp;

namespace Toshi
{

// The movies are 640 x 448. Three textures of 256 x 256 side by side cover the width, two rows of them the height.
// The buffer that the textures start from is never freed.
bool ABINKMoviePlayer::InitializeVideoResource()
{
    TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    TTextureFactory* factory = static_cast<TTextureFactory*>(renderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(18)));
    int bytesPerPixel;
    TTEXTURERESOURCEFORMAT format;
    int flags;
    if (renderer->Supports32BitTextures())
    {
        bytesPerPixel = 4;
        format = static_cast<TTEXTURERESOURCEFORMAT>(1);
        flags = 0x20;
    }
    else
    {
        bytesPerPixel = 2;
        format = static_cast<TTEXTURERESOURCEFORMAT>(3);
        flags = 8;
    }
    int size = bytesPerPixel << 16;
    void* data = tmalloc(size, 0, -1);
    TSystem::MemSet(data, 0xFF, size);
    TSpriteShader* shader = AGUISystem::GetGUISystem()->GetShader();
    for (int i = 0; i < NUM_TILES; i++)
    {
        m_apTileTextures[i] = factory->CreateEx(data, size, 256, 256, 1, format, flags);
        m_apTileTextures[i]->SetAddressModeMode(static_cast<TTextureResource::ADDRESSMODE>(2));
        m_apTileTextures[i]->Validate();
        m_apTileMaterials[i] = shader->CreateMaterial(0);
        m_apTileMaterials[i]->Create();
        m_apTileMaterials[i]->SetTexture(m_apTileTextures[i]);
        m_apTileMaterials[i]->vf12(6);
        m_apTileMaterials[i]->Validate();
        m_aTiles[i].m_pTexture = m_apTileTextures[i];
        m_aTiles[i].m_pMaterial = m_apTileMaterials[i];
    }

    // The places of the textures in the frame, and the part of each that is used
    m_aTiles[0].m_fLeft = 0.0f;
    m_aTiles[0].m_fTop = 0.0f;
    m_aTiles[0].m_fRight = 256.0f;
    m_aTiles[0].m_fBottom = 256.0f;
    m_aTiles[0].m_fU0 = 0.0f;
    m_aTiles[0].m_fV0 = 0.0f;
    m_aTiles[0].m_fU1 = 1.0f;
    m_aTiles[0].m_fV1 = 1.0f;

    m_aTiles[1].m_fLeft = 256.0f;
    m_aTiles[1].m_fTop = 0.0f;
    m_aTiles[1].m_fRight = 512.0f;
    m_aTiles[1].m_fBottom = 256.0f;
    m_aTiles[1].m_fU0 = 0.0f;
    m_aTiles[1].m_fV0 = 0.0f;
    m_aTiles[1].m_fU1 = 1.0f;
    m_aTiles[1].m_fV1 = 1.0f;

    m_aTiles[2].m_fLeft = 512.0f;
    m_aTiles[2].m_fTop = 0.0f;
    m_aTiles[2].m_fRight = 640.0f;
    m_aTiles[2].m_fBottom = 256.0f;
    m_aTiles[2].m_fU0 = 0.0f;
    m_aTiles[2].m_fV0 = 0.0f;
    m_aTiles[2].m_fU1 = 0.5f;
    m_aTiles[2].m_fV1 = 1.0f;

    m_aTiles[3].m_fLeft = 0.0f;
    m_aTiles[3].m_fTop = 256.0f;
    m_aTiles[3].m_fRight = 256.0f;
    m_aTiles[3].m_fBottom = 448.0f;
    m_aTiles[3].m_fU0 = 0.0f;
    m_aTiles[3].m_fV0 = 0.0f;
    m_aTiles[3].m_fU1 = 1.0f;
    m_aTiles[3].m_fV1 = 0.75f;

    m_aTiles[4].m_fLeft = 256.0f;
    m_aTiles[4].m_fTop = 256.0f;
    m_aTiles[4].m_fRight = 512.0f;
    m_aTiles[4].m_fBottom = 448.0f;
    m_aTiles[4].m_fU0 = 0.0f;
    m_aTiles[4].m_fV0 = 0.0f;
    m_aTiles[4].m_fU1 = 1.0f;
    m_aTiles[4].m_fV1 = 0.75f;

    m_aTiles[5].m_fLeft = 512.0f;
    m_aTiles[5].m_fTop = 256.0f;
    m_aTiles[5].m_fRight = 640.0f;
    m_aTiles[5].m_fBottom = 448.0f;
    m_aTiles[5].m_fU0 = 0.0f;
    m_aTiles[5].m_fV0 = 0.0f;
    m_aTiles[5].m_fU1 = 0.5f;
    m_aTiles[5].m_fV1 = 0.75f;
    return true;
}

} // namespace Toshi
