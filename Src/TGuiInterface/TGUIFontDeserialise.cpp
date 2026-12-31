// TGUIFont::Deserialise: reads the definition of a font.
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

bool TGUIFont::Deserialise(const PProperties* properties)
{
    if (!TGUIDeserialisable::Deserialise(properties)) {
        return false;
    }
    TSystem::GetCStringPool();
    const PPropertyValue* value = GetRequiredProperty(properties, str_name, PPropertyValue::TYPE_TPCSTRING);
    if (value == 0) {
        return false;
    }
    TPCString name(value->GetTPCString());
    value = GetRequiredProperty(properties, str_height, PPropertyValue::TYPE_INT);
    if (value == 0) {
        return false;
    }
    int height = value->GetInteger();
    value = GetRequiredProperty(properties, str_spacing, PPropertyValue::TYPE_INT);
    if (value == 0) {
        return false;
    }
    int spacing = value->GetInteger();
    m_oName = name;
    m_iFontHeight = height;
    m_iSpacing = spacing;

    const PProperties::PProperty* property;
    TQList<PProperties::PProperty>::Iterator it;
    it = properties->Begin();
    while ((property = properties->FindProperty(str_texture, it)) != 0) {
        const PPropertyValue* texture = property->GetValue();
        if (texture->GetType() != PPropertyValue::TYPE_TPCSTRING) {
            GetInterface()->Error(TCString("TGUIFont: Incorrect type of 'texture' property"));
        }
        AddTexture(GetInterface()->GetTextureFactory()->GetTextureID(texture->GetTPCString()));
    }

    // a glyph's sub name is its character
    it = properties->Begin();
    while ((property = properties->FindProperty(str_glyph, it)) != 0) {
        const PPropertyValue* glyphValue = property->GetValue();
        TPCString characterName(property->GetName().GetSubName());
        unsigned short character;
        if (!StringToChar(TCString(characterName.GetCString().GetString(0)), character)) {
            GetInterface()->Error(TCString("TGUIFont: Unknown format for UNICODE character '") + characterName + "'");
            continue;
        }
        if (glyphValue->GetType() != PPropertyValue::TYPE_ARRAY) {
            GetInterface()->Error(TCString("TGUIFont: Incorrect type of 'glyph' property"));
        }
        const PPropertyValueArray* values = glyphValue->GetArray();
        TGUIFontGlyph* glyph = new TGUIFontGlyph(character);
        if (glyph->Deserialise(this, *values) == true) {
            AddGlyph(glyph);
        }
        delete glyph;
    }
    return true;
}

} // namespace Toshi
