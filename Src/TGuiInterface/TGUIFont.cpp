// TGUIFont accessors. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIFont.h"
#include "TGUIFontGlyph.h"
#include "TGUITextureSection.h"
#include "TMath.h"

namespace Toshi {

// The glyph that is drawn for a character the font does not have: the symbol for NUL
static const unsigned short CHARACTER_MISSING = 0x2400;

TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* TGUIFont::ms_oPropertySetOrdered;
TArray<TGUIPropertySpec*>* TGUIFont::ms_oPropertySet;

TGUIFont::TGUIFont()
    : m_pInterface(0), m_iFontID(0), m_oTextures(10), m_oGlyphMap(17), m_iFontHeight(0), m_iSpacing(1)
{
}

// The copy gets glyphs of its own, but not the font height
TGUIFont::TGUIFont(const TGUIFont& other)
    : m_pInterface(other.m_pInterface), m_oName(other.m_oName), m_iFontID(0), m_oTextures(other.m_oTextures), m_oGlyphMap(17),
      m_iSpacing(other.m_iSpacing)
{
    for (TNodeList<TGUITextureSection>::Iterator it = other.m_oGlyphs.Begin(); it != other.m_oGlyphs.End(); ++it) {
        TGUIFontGlyph* glyph = static_cast<TGUIFontGlyph*>(it->Clone());
        m_oGlyphMap.Insert(glyph->GetCharacter(), glyph);
        m_oGlyphs.InsertTail(glyph);
    }
}

TGUIFont::~TGUIFont()
{
}

const TArray<TGUIPropertySpec*>* TGUIFont::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* TGUIFont::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void TGUIFont::SetInterface(TGUIInterface* gui)
{
    m_pInterface = gui;
}

TGUIInterface* TGUIFont::GetInterface() const
{
    return m_pInterface;
}

TArray<short>& TGUIFont::GetTextureList()
{
    return m_oTextures;
}

// The glyph whose texture section has the name, or none
TGUIFontGlyph* TGUIFont::GetGlyph(const TPCString& name) const
{
    for (TNodeList<TGUITextureSection>::Iterator it = m_oGlyphs.Begin(); it != m_oGlyphs.End(); ++it) {
        if (it->GetName() == name) {
            return static_cast<TGUIFontGlyph*>(it.Get());
        }
    }
    return 0;
}

TNodeList<TGUITextureSection>& TGUIFont::GetGlyphList()
{
    return m_oGlyphs;
}

void TGUIFont::SetSpacing(int spacing)
{
    m_iSpacing = spacing;
}

void TGUIFont::SetFontHeight(int height)
{
    m_iFontHeight = height;
}

void TGUIFont::SetName(const TPCString& name)
{
    m_oName = name;
}

bool TGUIFont::Create(const TPCString& name, int height, int spacing)
{
    m_oName = name;
    m_iFontHeight = height;
    m_iSpacing = spacing;
    return true;
}

float TGUIFont::ms_fScaleY = 1.0f;
float TGUIFont::ms_fScaleX = 1.0f;

void TGUIFont::SetScale(float scaleX, float scaleY)
{
    ms_fScaleX = scaleX;
    ms_fScaleY = scaleY;
}

TClass TGUIFont::m_sClass("TGUIFont", &TGUIDeserialisable::m_sClass, TGUIFont::CreateObject, TGUIFont::CreateObjectInPlace,
                          TGUIFont::InitialiseStatic, TGUIFont::DeinitialiseStatic, 0x10000);

TObject* __stdcall TGUIFont::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIFont;
}

TObject* __stdcall TGUIFont::CreateObject()
{
    return new TGUIFont;
}

TClass& TGUIFont::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIFont::CharToString(unsigned short character, TCString& string)
{
    // printable ASCII as itself, anything else as its code point
    if (character > ' ' && character < 0x7F)
    {
        string.Format("%c", character);
    }
    else
    {
        string.Format("U+%04x", character);
    }
}

TGUIFont* TGUIFont::Clone() const
{
    return new TGUIFont(*this);
}

TGUIFontGlyph* TGUIFont::GetGlyph(unsigned short character) const
{
    TGUIFontGlyph* glyph = 0;
    m_oGlyphMap.Find(character, glyph);
    return glyph;
}

void TGUIFont::GetCharacterDimensions(unsigned short character, int& width, int& height) const
{
    TGUIFontGlyph* glyph = GetGlyph(character);
    if (!glyph) {
        glyph = GetGlyph(CHARACTER_MISSING);
    }
    if (glyph) {
        width = glyph->GetWidth() + glyph->GetKerningLeft() + glyph->GetKerningRight();
        height = glyph->GetHeight();
    } else {
        width = 0;
        height = 0;
    }
}

bool TGUIFont::IsCharacterDefined(unsigned short character) const
{
    return m_oGlyphMap.Contains(character);
}

unsigned short TGUIFont::GetLowestCharacter() const
{
    unsigned short lowest = TMath::MAXWCHAR;
    for (TNodeList<TGUITextureSection>::Iterator it = m_oGlyphs.Begin(); it != m_oGlyphs.End(); ++it) {
        lowest = TMath::Min(static_cast<TGUIFontGlyph*>(it.Get())->GetCharacter(), lowest);
    }
    return lowest;
}

unsigned short TGUIFont::GetHighestCharacter() const
{
    unsigned short highest = 0;
    for (TNodeList<TGUITextureSection>::Iterator it = m_oGlyphs.Begin(); it != m_oGlyphs.End(); ++it) {
        highest = TMath::Max(static_cast<TGUIFontGlyph*>(it.Get())->GetCharacter(), highest);
    }
    return highest;
}

// The size of the string on one line, with the spacing after every character
void TGUIFont::GetStringDimensions(const TWString& string, int& width, int& height) const
{
    width = 0;
    height = m_iFontHeight;
    for (int i = 0; i < string.Length(); i++) {
        unsigned short character = string[i];
        int characterWidth = 0;
        int characterHeight = 0;
        GetCharacterDimensions(character, characterWidth, characterHeight);
        width += characterWidth + m_iSpacing;
    }
}

void __stdcall TGUIFont::DeinitialiseStatic()
{
    for (TArray<TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

} // namespace Toshi
