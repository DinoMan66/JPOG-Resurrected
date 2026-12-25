// AGUIPicture
#include "AGUIRenderClasses.h"
#include "TNewDelete.h"

Toshi::TCString& AGUIPicture::GetFileName()
{
    return m_oFileName;
}

void AGUIPicture::Create(const char* fileName, Toshi::TSpriteShader* shader)
{
    m_oFileName = fileName;
    m_pShader = shader;
    Cache();
}

void AGUIPicture::Delete()
{
    Flush();
    delete this;
}
