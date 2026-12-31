// AGUIMatLibPicture
#include "AGUIRenderClasses.h"
#include "TRenderInterface.h"
#include "TMaterialLibrary.h"
#include "AApplication.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AGUIMatLibPicture::Create(Toshi::TSpriteShader* shader)
{
    m_pShader = shader;
}

void AGUIMatLibPicture::UnloadMaterialLibrary()
{
    Toshi::TRenderInterface::GetRenderer()->GetMaterialLibraryManager()->UnloadMaterialLibrary(m_unk20);
    m_unk20 = -1;
}

void AGUIMatLibPicture::SetFile(const char* fileName)
{
    if (m_oFileName != fileName)
    {
        Flush();
    }
    m_oFileName = fileName;
    if (!m_oFileName.IsEmpty())
    {
        int slash = m_oFileName.FindReverse('/', -1);
        int dot = m_oFileName.FindReverse('.', -1);
        m_oName = m_oFileName.Mid(slash + 1, dot - slash - 1);
    }
}

// A screen with 16 bit colours, a card without 32 bit textures and a texture quality below the highest take the library with 16 in its name
void AGUIMatLibPicture::LoadMaterialLibrary()
{
    Toshi::TCString suffix("16");
    Toshi::TMaterialLibraryManager* manager = Toshi::TRenderInterface::GetRenderer()->GetMaterialLibraryManager();
    int screenDepth = 32;
    AOptionLogic optionLogic;
    g_oTheApp.GetRootTask()->GetOptions()->GetOption("ScreenDepth", screenDepth);
    AOptionLogic::LMH textureQuality;
    optionLogic.GetOption(static_cast<AOptionLogic::OPTION>(1), textureQuality);
    bool use16Bit = screenDepth == 16 || !Toshi::TRenderInterface::GetRenderer()->Supports32BitTextures() || textureQuality != AOptionLogic::LMH_HIGH;
    if (use16Bit == true)
    {
        int dot = m_oFileName.FindReverse('.', -1);
        Toshi::TCString fileName(m_oFileName.Mid(0, dot) + suffix + m_oFileName.Mid(dot, m_oFileName.Length()));
        m_unk20 = manager->LoadMaterialLibrary(fileName);
    }
    if (m_unk20 == -1 || !use16Bit)
    {
        m_unk20 = manager->LoadMaterialLibrary(m_oFileName.GetString(0));
    }
}
