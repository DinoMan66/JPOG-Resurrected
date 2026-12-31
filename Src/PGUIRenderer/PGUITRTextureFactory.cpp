// GUI texture factory and its textures: class functions and accessors.
#define PGUIRENDERER_EXPORTS
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TSpriteShader.h"
#include "TSystem.h"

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
    if (id < 0 || id >= m_oTextures.Count()) {
        return false;
    }
    if (m_oTextures[id]) {
        return true;
    }
    return false;
}

Toshi::TSpriteShader* PGUITRTextureFactory::GetShader()
{
    return m_pDisplayContext->GetShader();
}

PGUITRTextureFactory::Texture* PGUITRTextureFactory::GetTexture(short id)
{
    return m_oTextures[id];
}

short PGUITRTextureFactory::GetNextTextureID(short id) const
{
    if (id < m_oTextures.Count() - 1)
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
    m_oTextures[id]->SetFlag(flag, enable);
}

bool PGUITRTextureFactory::GetTextureFlag(short id, TextureFlag flag) const
{
    return m_oTextures[id]->GetFlag(flag);
}

PGUITRTextureFactory::Texture::~Texture()
{
    Invalidate();
}

void PGUITRTextureFactory::SetTextureRoot(const Toshi::TCString& root)
{
    m_oTextureRoot = (const char*)root;
}

// The texture with the name, or none
PGUITRTextureFactory::Texture* PGUITRTextureFactory::GetTexture(const TPCString& name)
{
    short id = GetTextureID(name);
    if (id < 0) {
        return 0;
    }
    return m_oTextures[id];
}

const TPCString& PGUITRTextureFactory::GetTextureName(short id) const
{
    return m_oTextures[id]->GetName();
}

short PGUITRTextureFactory::GetTextureHeight(short id) const
{
    return m_oTextures[id]->GetHeight();
}

short PGUITRTextureFactory::GetTextureWidth(short id) const
{
    return m_oTextures[id]->GetWidth();
}

PGUITRTextureFactory::PGUITRTextureFactory()
    : m_oTextures(10)
{
}

PGUITRTextureFactory::~PGUITRTextureFactory()
{
}

void PGUITRTextureFactory::Texture::SetMaterial(Toshi::TSpriteMaterial* material, int width, int height)
{
    Invalidate();
    m_pMaterial = material;
    m_iWidth = width;
    m_iHeight = height;
}

void PGUITRTextureFactory::ResolveMaterials()
{
    for (Toshi::TArray<Texture*>::Iterator it(m_oTextures); it.IsValid(); ++it) {
        if (*it) {
            (*it)->Validate();
        }
    }
}

// Adds a colour to a palette unless it is there already; returns its index.
unsigned char PGUITRTextureFactory::InsertColour(unsigned int* palette, unsigned char& count, unsigned int colour)
{
    for (int i = 0; i < count; i++) {
        if (*palette == colour) {
            return i;
        }
        palette++;
    }
    *palette = colour;
    return count++;
}

PGUITRTextureFactory::Texture::Texture(const TPCString& name, PGUITRTextureFactory* factory, bool validate)
    : m_name(name), m_pFactory(factory), m_pMaterial(0), m_pTexture(0), m_iWidth(-1), m_iHeight(-1), m_unk1C(false)
{
    if (validate) {
        Validate();
    }
}

PGUITRTextureFactory::Texture::Texture(const TPCString& name, PGUITRTextureFactory* factory, Toshi::TSpriteMaterial* material, int width,
                                       int height)
    : m_name(name), m_pFactory(factory), m_pMaterial(material), m_pTexture(0), m_iWidth(width), m_iHeight(height), m_unk1C(false)
{
    Validate();
}

// A texture without a name keeps nothing it could load again, so its resources go
void PGUITRTextureFactory::Texture::Invalidate()
{
    if (m_name.IsEmpty()) {
        if (m_pMaterial != 0) {
            m_pMaterial->DestroyResource();
            m_pMaterial = 0;
        }
        if (m_pTexture != 0) {
            m_pTexture->DestroyResource();
            m_pTexture = 0;
        }
    }
}

PGUITRTextureFactory::TextureSet::TextureSet(PGUITRTextureFactory* factory)
    : m_pFactory(factory)
{
}

PGUITRTextureFactory::TextureSet::~TextureSet()
{
}

void PGUITRTextureFactory::TextureSet::Add(const char* name)
{
    short id = m_pFactory->ReserveTextureID(Toshi::TSystem::GetCStringPool()->Get(name));
    Texture* texture = m_pFactory->m_oTextures[id];
    InsertTail(new Toshi::TNodeWrapper<Texture>(texture));
}

short PGUITRTextureFactory::FindTextureID(const TPCString& name)
{
    for (Toshi::TArray<Texture*>::Iterator it(m_oTextures); it.IsValid(); ++it) {
        if (*it) {
            if ((*it)->GetName() == name) {
                return it.m_index;
            }
        }
    }
    return -1;
}

// Every pixel is either fully transparent or fully opaque: its last byte is 0 or 255
bool PGUITRTextureFactory::TestRGBA16(unsigned char* data, int width, int height, int rowSize, int pixelSize)
{
    unsigned char* alpha = data + pixelSize - 1;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < rowSize; x += pixelSize) {
            if (*alpha != 0 && *alpha != 0xFF) {
                return false;
            }
            alpha += pixelSize;
        }
    }
    return true;
}

int PGUITRTextureFactory::GetTextureCount() const
{
    return m_oTextures.Count();
}
