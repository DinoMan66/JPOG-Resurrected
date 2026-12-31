// Z:\Toshi\Source\TGUI - TGUIFontGlyph. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TGUIFontGlyph.h"
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIFont.h"
#include "TGUIInterface.h"
#include "TGUITextureFactory.h"
#include "TSystem.h"

namespace Toshi {

TGUIFontGlyph* TGUIFontGlyph::Clone() const
{
    return new TGUIFontGlyph(*this);
}

TGUIFontGlyph::TGUIFontGlyph()
    : m_usCharacter(0), m_sBaseline(0), m_sKerningLeft(0), m_sKerningRight(0)
{
}

TGUIFontGlyph::TGUIFontGlyph(unsigned short character)
    : m_usCharacter(character), m_sBaseline(0), m_sKerningLeft(0), m_sKerningRight(0)
{
}

TGUIFontGlyph::TGUIFontGlyph(const TGUIFontGlyph& other)
    : TGUITextureSection(other), m_usCharacter(other.m_usCharacter), m_sBaseline(other.m_sBaseline),
      m_sKerningLeft(other.m_sKerningLeft), m_sKerningRight(other.m_sKerningRight)
{
}

TGUIFontGlyph::~TGUIFontGlyph()
{
}

TGUIFontGlyph::TGUIFontGlyph(short texture, const TPCString& name, int x, int y, int width, int height, unsigned short character,
                             short baseline, short kerningLeft, short kerningRight)
    : TGUITextureSection(texture, name, x, y, width, height, 0, false, false, false), m_usCharacter(character), m_sBaseline(baseline),
      m_sKerningLeft(kerningLeft), m_sKerningRight(kerningRight)
{
}

// The values in the order of the file: the character, the texture, the size, the position, the baseline and the kerning. The last
// three may be missing.
bool TGUIFontGlyph::Deserialise(TGUIFont* font, const PPropertyValueArray& values)
{
    if (values[1].GetType() == PPropertyValue::TYPE_TPCSTRING) {
        SetTexture(font->GetInterface()->FindTexture(values[1].GetTPCString()));
        if (GetTexture() == -1) {
            font->GetInterface()->Error(TCString("TGUIFont: Couldn't find texture named '") + values[1].GetTPCString()->GetString(0) + "'");
            return false;
        }
    }
    if (values[0].GetType() == PPropertyValue::TYPE_TPCSTRING) {
        SetName(values[0].GetTPCString());
    }
    if (values[2].GetType() == PPropertyValue::TYPE_INT) {
        SetWidth(values[2].GetInteger());
    }
    if (values[3].GetType() == PPropertyValue::TYPE_INT) {
        SetHeight(values[3].GetInteger());
    }
    if (values[4].GetType() == PPropertyValue::TYPE_INT) {
        SetX(values[4].GetInteger());
    }
    if (values[5].GetType() == PPropertyValue::TYPE_INT) {
        SetY(values[5].GetInteger());
    }
    if (values.Count() > 6) {
        if (values[6].GetType() == PPropertyValue::TYPE_INT) {
            m_sBaseline = values[6].GetInteger();
        }
        if (values[7].GetType() == PPropertyValue::TYPE_INT) {
            m_sKerningLeft = values[7].GetInteger();
        }
        if (values[8].GetType() == PPropertyValue::TYPE_INT) {
            m_sKerningRight = values[8].GetInteger();
        }
    }
    return true;
}

bool TGUIFontGlyph::Serialise(TGUIFont* font, PPropertyValueArray& values)
{
    TSystem::GetCStringPool();
    values.SetCount(9);
    values[0] = PPropertyValue(GetName());
    values[1] = PPropertyValue(font->GetInterface()->GetTextureFactory()->GetTextureName(GetTexture()));
    values[2] = PPropertyValue(GetWidth());
    values[3] = PPropertyValue(GetHeight());
    values[4] = PPropertyValue(GetX());
    values[5] = PPropertyValue(GetY());
    values[6] = PPropertyValue(m_sBaseline);
    values[7] = PPropertyValue(m_sKerningLeft);
    values[8] = PPropertyValue(m_sKerningRight);
    return true;
}

} // namespace Toshi
