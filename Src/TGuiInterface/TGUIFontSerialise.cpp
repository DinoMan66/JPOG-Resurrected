// TGUIFont::Serialise: writes a font definition.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIFont.h"
#include "TGUIFontGlyph.h"
#include "TGUIInterface.h"
#include "TGUITextureFactory.h"
#include "TSystem.h"

namespace Toshi {

TPCString TGUIFont::str_name;
TPCString TGUIFont::str_height;
TPCString TGUIFont::str_width;
TPCString TGUIFont::str_spacing;
TPCString TGUIFont::str_texture;
TPCString TGUIFont::str_glyph;
TPCString TGUIFont::str_kernleft;
TPCString TGUIFont::str_kernright;

// The textures are numbered from 1; a glyph is written under its character
bool TGUIFont::Serialise(PProperties* properties)
{
    if (!TGUIDeserialisable::Serialise(properties)) {
        return false;
    }
    TCStringPool* pool = TSystem::GetCStringPool();
    properties->PutProperty(str_name, PPropertyValue(m_oName));
    properties->PutProperty(str_height, PPropertyValue(m_iFontHeight));
    properties->PutProperty(str_spacing, PPropertyValue(m_iSpacing));
    int index = 1;
    TArray<short>::Iterator end = m_oTextures.End();
    for (TArray<short>::Iterator it = m_oTextures.Begin(); it != end; ++it) {
        short texture = *it;
        properties->PutProperty(str_texture, pool->Get(index++), PPropertyValue(GetInterface()->GetTextureFactory()->GetTextureName(texture)));
    }
    for (TNodeList<TGUITextureSection>::Iterator glyph = m_oGlyphs.Begin(); glyph != m_oGlyphs.End(); ++glyph) {
        PPropertyValueArray* values = new PPropertyValueArray;
        TGUIFontGlyph* fontGlyph = static_cast<TGUIFontGlyph*>(glyph.Get());
        if (fontGlyph->Serialise(this, *values) == true) {
            TCString character;
            CharToString(fontGlyph->GetCharacter(), character);
            properties->PutProperty(str_glyph, TSystem::GetCStringPool()->Get(character), PPropertyValue(values));
        }
        delete values;
    }
    return true;
}

} // namespace Toshi
