// Toshi::TTextureFactoryHAL.
// Source unit: Z:\Toshi\Source\TRenderD3D\TTextureFactoryD3D.cpp (path string in the binary).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTextureFactoryHAL.h"
#include "TTextureResource.h"
#include "TRenderInterface.h"
#include "TSystem.h"

namespace Toshi {

TTextureFactoryHAL::TTextureFactoryHAL()
{
}

TTextureFactoryHAL::~TTextureFactoryHAL()
{
}

void TTextureFactoryHAL::Dump()
{
    TTextureFactory::Dump();
}

TTextureResource* TTextureFactoryHAL::CreateTextureFromFile(const char* fileName, unsigned int flags)
{
    TTextureResource* texture = FindTexture(fileName);
    if (texture != 0)
        return texture;
    texture = TTextureResource::CreateHAL(GetRenderer(), 0, this);
    texture->Create(fileName, flags);
    RegisterTexture(fileName, texture);
    texture->Validate();
    return texture;
}

// A texture made from memory is registered as "mtex:" and a hexadecimal number
TTextureResource* TTextureFactoryHAL::CreateTextureFromMemory(void* data, unsigned int dataSize, unsigned int flags,
                                                              unsigned int width, unsigned int height)
{
    static char s_szName[52];
    static int s_iCount;
    s_szName[0] = 'm';
    s_szName[1] = 't';
    s_szName[2] = 'e';
    s_szName[3] = 'x';
    s_szName[4] = ':';
    TSystem::StringIntToString(s_iCount++, s_szName + 5, 16);
    TTextureResource* texture = TTextureResource::CreateHAL(GetRenderer(), 0, this);
    texture->Create(data, dataSize, flags, width, height);
    RegisterTexture(s_szName, texture);
    return texture;
}

TTextureResource* TTextureFactoryHAL::CreateEx(void* data, unsigned int dataSize, unsigned int width, unsigned int height,
                                               unsigned int mipLevels, TTEXTURERESOURCEFORMAT format, unsigned int flags)
{
    static char s_szName[52];
    static int s_iCount;
    s_szName[0] = 'm';
    s_szName[1] = 't';
    s_szName[2] = 'e';
    s_szName[3] = 'x';
    s_szName[4] = ':';
    TSystem::StringIntToString(s_iCount++, s_szName + 5, 16);
    TTextureResource* texture = TTextureResource::CreateHAL(GetRenderer(), 0, this);
    texture->CreateEx(data, dataSize, width, height, mipLevels, format, flags);
    RegisterTexture(s_szName, texture);
    return texture;
}

TOSHI_DEFINE_CLASS(TTextureFactoryHAL, TTextureFactory)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TTextureFactoryHAL)

} // namespace Toshi
