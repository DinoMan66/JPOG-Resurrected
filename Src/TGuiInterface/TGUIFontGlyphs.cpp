// TGUIFont: the glyphs of a font, their textures and the text that is made of them. The original file name is not in
// the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include <stdio.h>
#include "TNewDelete.h"
#include "TGUIFont.h"
#include "TGUIFontGlyph.h"
#include "TLString.h"
#include "TCString.h"
#include "TSystem.h"

namespace Toshi {

// A character that the font already has is left alone
void TGUIFont::AddGlyph(TGUIFontGlyph* glyph)
{
    if (GetGlyph(glyph->GetCharacter())) {
        return;
    }
    AddTexture(glyph->GetTexture());
    m_oGlyphMap.Insert(glyph->GetCharacter(), glyph);
    m_oGlyphs.InsertTail(glyph);
}

void TGUIFont::RemoveGlyph(TGUIFontGlyph* glyph)
{
    m_oGlyphMap.Remove(glyph->GetCharacter());
    m_oGlyphs.Remove(glyph);
}

void TGUIFont::AddTexture(short texture)
{
    if (!m_oTextures.FindUnsorted(texture).IsValid()) {
        m_oTextures.Add(texture);
    }
}

// The glyphs that lie on the texture go with it
void TGUIFont::RemoveTexture(short texture)
{
    TNodeList<TGUITextureSection>::Iterator it = m_oGlyphs.Begin();
    while (it != m_oGlyphs.End()) {
        TGUIFontGlyph* glyph = static_cast<TGUIFontGlyph*>(it.Get());
        ++it;
        if (glyph->GetTexture() == texture) {
            RemoveGlyph(glyph);
            delete glyph;
        }
    }
    m_oTextures.Remove(m_oTextures.FindUnsorted(texture).m_index);
}

// Reads "U+" and a hexadecimal number, or a single character
bool __stdcall TGUIFont::StringToChar(const TCString& string, unsigned short& character)
{
    if (string.IsEmpty()) {
        return false;
    }
    if ((string[0] == 'U' || string[0] == 'u') && string[1] == '+') {
        int code;
        if (sscanf(string.GetString(0) + 2, "%x", &code) == 1) {
            character = code;
            return true;
        }
        return false;
    }
    if (string[1] == 0) {
        character = string[0];
        return true;
    }
    return false;
}

// The rules for where a line may end depend on the writing system of the language
void TGUIFont::BreakString(const TWString& string, TGUIFormattedText* text, TGUIAlignment alignment, const TGUIColour& colour, int& width,
                           int& height, int maxWidth, int maxHeight) const
{
    switch (TSystem::GetLocale()->GetCurrentLocaleInfo()->GetLineBreakRule()) {
    case TLocaleInfo::LINEBREAK_EUROPEAN:
        BreakStringEuropean(string, text, alignment, colour, width, height, maxWidth, maxHeight);
        break;
    case TLocaleInfo::LINEBREAK_JAPANESE:
        BreakStringJapanese(string, text, alignment, colour, width, height, maxWidth, maxHeight);
        break;
    }
}

} // namespace Toshi
