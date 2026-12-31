// Toshi::TGUIFont (TGuiInterface.dll): a bitmap font of the GUI - a name, an id, the textures its glyphs live
// on and the list of glyph sections. Fonts are kept in TGUIInterface's font list. Only the accessors are written so far.
#ifndef TGUIFONT_H
#define TGUIFONT_H
#include "TGUIAPI.h"
#include "TGUIDeserialisable.h"
#include "TArray.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TGUIColour.h"
#include "TGUIAlignment.h"
#include "TKeyHashMap.h"

namespace Toshi {

class TGUIFontGlyph;
class TGUIFormattedText;

class TGUIInterface;
class TGUITextureSection;

class TGUI_API TGUIFont : public TGUIDeserialisable, public TNodeList<TGUIFont>::TNode
{
public:
    TGUIFont();
    virtual ~TGUIFont();
    virtual TClass& GetClass() const;      // slot 0
    virtual bool Deserialise(const PProperties* properties);        // slot 3
    virtual bool Serialise(PProperties* properties);                // slot 4
    static TClass m_sClass;

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual void SetInterface(TGUIInterface* gui);                  // slot 9
    virtual TGUIInterface* GetInterface() const;                    // slot 10

    TArray<short>& GetTextureList();
    TNodeList<TGUITextureSection>& GetGlyphList();
    TGUIFontGlyph* GetGlyph(const TPCString& name) const;
    TGUIFontGlyph* GetGlyph(unsigned short character) const;
    bool IsCharacterDefined(unsigned short character) const;
    unsigned short GetLowestCharacter() const;
    unsigned short GetHighestCharacter() const;
    void GetCharacterDimensions(unsigned short character, int& width, int& height) const;
    void GetStringDimensions(const TWString& string, int& width, int& height) const;
    virtual TGUIFont* Clone() const;                                // slot 13
    void SetSpacing(int spacing);
    int GetSpacing() const { return m_iSpacing; }
    void SetFontHeight(int height);
    int GetFontHeight() const { return m_iFontHeight; }
    const TPCString& GetName() const
    {
        return m_oName;
    }
    void SetName(const TPCString& name);
    bool Create(const TPCString& name, int height, int spacing);
    void SetFontID(int id)      // inline: TGUIInterface::AddFont has it inlined
    {
        m_iFontID = id;
    }
    int GetFontID() const { return m_iFontID; }     // inline: PGUITRDisplayContext::DrawLabel has it and the next two inlined
    static void SetScale(float scaleX, float scaleY);
    static void __stdcall CharToString(unsigned short character, TCString& string);

protected:
    virtual const TArray<TGUIPropertySpec*>* GetPropertyInfoSet() const;       // slot 11
    virtual const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

private:
    TGUIFont(const TGUIFont& other);

    // the names of the properties of a font definition
    static TPCString str_name;
    static TPCString str_height;
    static TPCString str_width;
    static TPCString str_spacing;
    static TPCString str_texture;
    static TPCString str_glyph;
    static TPCString str_kernleft;
    static TPCString str_kernright;
    static TPCString str_xpos;
    static TPCString str_ypos;
    // The characters that may not start a line, and those that may not end one (BreakStringJapanese)
    static THashMap<unsigned short, bool, THash<unsigned short>, TEqual<unsigned short> > ms_oJpnNoPreBreakTable;
    static THashMap<unsigned short, bool, THash<unsigned short>, TEqual<unsigned short> > ms_oJpnNoPostBreakTable;

    static TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static TArray<TGUIPropertySpec*>* ms_oPropertySet;
    static float ms_fScaleY;
    static float ms_fScaleX;

    TGUIInterface* m_pInterface;                // +0x10
    TPCString m_oName;                          // +0x14
    int m_iFontID;                              // +0x18
    TArray<short> m_oTextures;                  // +0x1C
    TNodeList<TGUITextureSection> m_oGlyphs;    // +0x2C
    THashMap<unsigned short, TGUIFontGlyph*, THash<unsigned short>, TEqual<unsigned short> > m_oGlyphMap;   // +0x3C name: guess
    int m_iFontHeight;                          // +0x48
    int m_iSpacing;                             // +0x4C

public:
    void AddGlyph(TGUIFontGlyph* glyph);
    void RemoveGlyph(TGUIFontGlyph* glyph);
    void AddTexture(short texture);
    void CleanupTextures();
    void RemoveTexture(short texture);
    static bool __stdcall StringToChar(const TCString& string, unsigned short& character);
    void BreakString(const TWString& string, TGUIFormattedText* text, TGUIAlignment alignment, const TGUIColour& colour, int& width,
                     int& height, int maxWidth, int maxHeight) const;
    void BreakStringEuropean(const TWString& string, TGUIFormattedText* text, TGUIAlignment alignment, const TGUIColour& colour,
                             int& width, int& height, int maxWidth, int maxHeight) const;
    void BreakStringJapanese(const TWString& string, TGUIFormattedText* text, TGUIAlignment alignment, const TGUIColour& colour,
                             int& width, int& height, int maxWidth, int maxHeight) const;
};

} // namespace Toshi
#endif
