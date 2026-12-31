// The texture factory's functions that call other functions of its classes out of line (TU-split rule, MATCHING_NOTES).
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TSpriteShader.h"

using Toshi::TPCString;

void PGUITRTextureFactory::TextureSet::Validate()
{
    for (Iterator it = Begin(); it != Iterator(End()); ++it) {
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
    int id = FindTextureID(name);
    if (id == -1) {
        id = AllocateTextureID();
        m_oTextures[id] = new Texture(name, this, false);
    }
    return id;
}

short PGUITRTextureFactory::GetTextureID(const TPCString& name)
{
    int id = FindTextureID(name);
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

// Turns an image into palette indices and collects its colours, 4 bits a channel, in the palette.
// A mask has one byte a pixel and only the colours 0 and white.
unsigned char PGUITRTextureFactory::QuantisePalette256(unsigned int* palette, unsigned char* source, int sourceWidth, int height, int width,
                                                       unsigned char* dest, int destWidth, int destHeight, int destPitch, int step, bool mask,
                                                       bool alpha)
{
    unsigned char count = 0;
    if (mask) {
        count = 2;
        palette[0] = 0;
        palette[1] = 0xFFFFFFFF;
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x += step) {
            if (mask) {
                if (*source == 0) {
                    dest[x] = 0;
                } else {
                    dest[x] = 1;
                }
                source++;
            } else if (alpha) {
                dest[x] = InsertColour(palette, count, (source[2] << 12) | (source[1] << 8) | (source[0] << 4) | source[3]);
                source += 4;
            } else {
                dest[x] = InsertColour(palette, count, (source[2] << 12) | (source[1] << 8) | (source[0] << 4));
                source += 3;
            }
        }
        dest += destPitch;
    }
    return count;
}

// Copies an image of 1, 3 or 4 bytes a pixel into one of 16 bits: 5 bits a colour and one bit for the alpha channel.
void PGUITRTextureFactory::QuantiseRGBA16(unsigned char* source, int width, int height, int pitch, int step, unsigned char* dest,
                                          int destWidth, int destHeight, int destPitch, int unk, bool mask, bool alpha)
{
    unsigned short* pixel = reinterpret_cast<unsigned short*>(dest);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            switch (step) {
            case 1:
                if (alpha) {
                    int grey = *source;
                    int opaque = grey == 0 ? 0 : 0x8000;
                    grey >>= 3;
                    *pixel = (grey << 10) | (grey << 5) | grey | opaque;
                } else {
                    int grey = *source >> 3;
                    *pixel = (grey << 10) | (grey << 5) | grey | 0x8000;
                }
                pixel++;
                source++;
                break;
            case 3:
                *pixel = ((source[2] >> 3) << 10) | ((source[1] >> 3) << 5) | (source[0] >> 3) | 0x8000;
                source += step;
                pixel++;
                break;
            case 4:
                if (alpha) {
                    *pixel = ((source[2] >> 3) << 10) | ((source[1] >> 3) << 5) | (source[0] >> 3) | ((source[3] >> 7) << 15);
                } else {
                    *pixel = ((source[2] >> 3) << 10) | ((source[1] >> 3) << 5) | (source[0] >> 3) | 0x8000;
                }
                pixel++;
                source += step;
                break;
            }
        }
    }
}

// The first free place in the list of textures, or a new one at its end.
short PGUITRTextureFactory::AllocateTextureID()
{
    int count = m_oTextures.Count();
    for (int i = 0; i < count; i++) {
        if (m_oTextures[i] == 0) {
            return i;
        }
    }
    count++;
    m_oTextures.Grow(count);
    return count - 1;
}
