// AGUITextureFactory: construction.
#include "AGUIRenderClasses.h"
#include "TNewDelete.h"

AGUITextureFactory::AGUITextureFactory()
{
}

Toshi::TTextureResource* AGUITextureFactory::LoadTTexture(const Toshi::TPCString& name, int& width, int& height)
{
    Toshi::TCString path;
    path = m_oTextureRoot + "/";
    path = path + name;
    return PGUITRTextureFactory::LoadTTexture(name, width, height);
}
