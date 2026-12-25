// AGUIMatLibPicture
#include "AGUIRenderClasses.h"
#include "TRenderInterface.h"
#include "TMaterialLibrary.h"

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
