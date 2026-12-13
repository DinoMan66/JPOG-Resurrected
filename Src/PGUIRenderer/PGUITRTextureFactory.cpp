// GUI texture factory and its textures: class functions and accessors.
#include "PGUIRenderer.h"
#include "TNewDelete.h"

using Toshi::TClass;
using Toshi::TObject;
using Toshi::TPCString;

void __stdcall PGUITRTextureFactory::DeinitialiseStatic()
{
}

void __stdcall PGUITRTextureFactory::InitialiseStatic()
{
}

TObject* __stdcall PGUITRTextureFactory::CreateObjectInPlace(void* p)
{
    return new (p) PGUITRTextureFactory;
}

TObject* __stdcall PGUITRTextureFactory::CreateObject()
{
    return new PGUITRTextureFactory;
}

TClass& PGUITRTextureFactory::GetClass() const
{
    return m_sClass;
}

bool PGUITRTextureFactory::Texture::IsValidated()
{
    return m_pMaterial != 0;
}

Toshi::TSpriteMaterial* PGUITRTextureFactory::Texture::GetMaterial() const
{
    return m_pMaterial;
}

void PGUITRTextureFactory::Texture::SetFlag(TextureFlag flag, bool enable)
{
    if (enable == true)
    {
        m_uiFlags |= flag;
    }
    else
    {
        // the original masks with the flag itself, not with its complement
        m_uiFlags &= flag;
    }
}

bool PGUITRTextureFactory::Texture::GetFlag(TextureFlag flag) const
{
    return (m_uiFlags & flag) != 0;
}

bool PGUITRTextureFactory::IsTextureIDValid(short id) const
{
    if (id < 0 || id >= m_iTextureCount)
    {
        return false;
    }
    if (m_ppTextures[id] == 0)
    {
        return false;
    }
    return true;
}

Toshi::TSpriteShader* PGUITRTextureFactory::GetShader()
{
    return m_pDisplayContext->GetShader();
}

PGUITRTextureFactory::Texture* PGUITRTextureFactory::GetTexture(short id)
{
    return m_ppTextures[id];
}

short PGUITRTextureFactory::GetNextTextureID(short id) const
{
    if (id < m_iTextureCount - 1)
    {
        return id + 1;
    }
    return -1;
}

short PGUITRTextureFactory::GetFirstTextureID() const
{
    return 0;
}

void PGUITRTextureFactory::SetTextureFlag(short id, TextureFlag flag, bool enable)
{
    m_ppTextures[id]->SetFlag(flag, enable);
}

bool PGUITRTextureFactory::GetTextureFlag(short id, TextureFlag flag) const
{
    return m_ppTextures[id]->GetFlag(flag);
}

short PGUITRTextureFactory::GetTextureHeight(short id) const
{
    return m_ppTextures[id]->GetHeight();
}

short PGUITRTextureFactory::GetTextureWidth(short id) const
{
    return m_ppTextures[id]->GetWidth();
}
