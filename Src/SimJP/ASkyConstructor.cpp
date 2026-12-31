// ASky: construction. The colours of the sky start as plain values; the textures of every weather come in a 16 bit
// form for a screen with 16 bit colours, a card without 32 bit textures or a texture quality below the highest.
#include "ASky.h"
#include "AApplication.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "ARootTask.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

ASky::ASky()
    : m_uiNumMeshes(0), m_unk08(0), m_ppMeshes(0), m_pUnkC8(0), m_pUnkD4(0), m_pClouds(0)
{
    m_unk0C = 0;
    m_unk10 = 0;
    m_unk20 = 0;
    m_unk1C = 0;
    m_fSkyRadius = 0.0f;
    m_unk14 = 0.0f;
    m_unkDC = false;
    m_oFrontTopColour.Set(1.0f, 0.0f, 0.0f);
    m_oFrontBotColour.Set(1.0f, 1.0f, 1.0f);
    m_oBackTopColour.Set(0.0f, 1.0f, 0.0f);
    m_oBackBotColour.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 5; i++)
    {
        m_apTextures[i] = 0;
    }
    int screenDepth = 32;
    AOptionLogic optionLogic;
    g_oTheApp.GetRootTask()->GetOptions()->GetOption("ScreenDepth", screenDepth);
    AOptionLogic::LMH textureQuality;
    optionLogic.GetOption(static_cast<AOptionLogic::OPTION>(1), textureQuality);
    bool use16Bit = !Toshi::TRenderInterface::GetRenderer()->Supports32BitTextures() || screenDepth == 16 || textureQuality != AOptionLogic::LMH_HIGH;
    if (use16Bit == true)
    {
        m_asTextureNames[0] = "Data/skynorm_16.dds";
        m_asTextureNames[1] = "Data/skyrainl_16.dds";
        m_asTextureNames[2] = "Data/skyrain_16.dds";
        m_asTextureNames[3] = "Data/skytorn_16.dds";
        m_asTextureNames[4] = "Data/skyheat_16.dds";
    }
    else
    {
        m_asTextureNames[0] = "Data/skynorm.dds";
        m_asTextureNames[1] = "Data/skyrainl.dds";
        m_asTextureNames[2] = "Data/skyrain.dds";
        m_asTextureNames[3] = "Data/skytorn.dds";
        m_asTextureNames[4] = "Data/skyheat.dds";
    }
}
