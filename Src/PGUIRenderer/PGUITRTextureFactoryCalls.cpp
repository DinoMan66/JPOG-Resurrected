// The texture factory's functions that call other functions of its classes out of line (TU-split rule, MATCHING_NOTES).
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TSpriteShader.h"

using Toshi::TPCString;

void PGUITRTextureFactory::TextureSet::Validate()
{
    for (Iterator it = Begin(); it != End(); ++it) {
        it->GetObject()->Validate();
    }
}

void PGUITRTextureFactory::ReplaceTexture(short id, Toshi::TTextureResource* texture)
{
    Texture* entry = GetTexture(id);
    if (entry->m_pTexture != 0) {
        entry->m_pTexture->DestroyResource();
    }
    entry->m_pMaterial->SetTexture(texture);
    entry->m_pTexture = texture;
    entry->m_iWidth = texture->GetWidth();
    entry->m_iHeight = texture->GetHeight();
}

void PGUITRTextureFactory::DestroyTexture(short id)
{
    Texture* texture = GetTexture(id);
    if (texture != 0) {
        delete texture;
    }
    m_oTextures[id] = 0;
}

// The id of the texture with the name; a new one gets an entry whose texture is loaded when it is needed
short PGUITRTextureFactory::ReserveTextureID(const TPCString& name)
{
    short id = FindTextureID(name);
    if (id == -1) {
        id = AllocateTextureID();
        m_oTextures[id] = new Texture(name, this, false);
    }
    return id;
}

short PGUITRTextureFactory::GetTextureID(const TPCString& name)
{
    short id = FindTextureID(name);
    if (id == -1) {
        id = AllocateTextureID();
        m_oTextures[id] = new Texture(name, this, false);
    }
    return id;
}

// Its callers in PGUITRTextureFactory.cpp call it out of line
const TPCString& PGUITRTextureFactory::Texture::GetName() const
{
    return m_name;
}
