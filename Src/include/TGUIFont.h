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

namespace Toshi {

class TGUIFontGlyph;
class TGUIFormattedText;

class TGUIInterface;
class TGUITextureSection;

class TGUI_API TGUIFont : public TGUIDeserialisable, public TNodeList<TGUIFont>::TNode
{
public:
    // A hash table of linked entries, seen in the destructor; the original does not name it. GetGlyph(character) uses it.
    class GlyphMap
    {
    public:
        struct Entry
        {
            Entry(unsigned short character, TGUIFontGlyph* glyph) : m_usCharacter(character), m_pGlyph(glyph), m_pNext(0) {}
            ~Entry() { delete m_pNext; }

            unsigned short m_usCharacter;       // +0x00
            TGUIFontGlyph* m_pGlyph;            // +0x04
            Entry* m_pNext;                     // +0x08 the entries of one bucket
        };

        GlyphMap(int bucketCount)
        {
            m_ppBuckets = 0;
            m_iCount = 0;
            SetBucketCount(bucketCount);
        }
        ~GlyphMap()
        {
            Clear();
            if (m_ppBuckets != 0)
            {
                delete[] m_ppBuckets;
                m_ppBuckets = 0;
            }
            m_iBucketCount = 0;
        }
        void SetBucketCount(int bucketCount)
        {
            m_ppBuckets = new Entry*[bucketCount];
            m_iBucketCount = bucketCount;
            m_iCount = 0;
            for (int i = 0; i < m_iBucketCount; i++)
                m_ppBuckets[i] = 0;
        }
        void Clear()
        {
            if (m_ppBuckets != 0)
            {
                for (int i = 0; i < m_iBucketCount; i++)
                {
                    if (m_ppBuckets[i] != 0)
                    {
                        delete m_ppBuckets[i];
                        m_ppBuckets[i] = 0;
                    }
                }
            }
            m_iCount = 0;
        }

        unsigned int GetBucket(unsigned short character) const
        {
            return character % (unsigned int)m_iBucketCount;
        }

        bool Contains(unsigned short character) const
        {
            for (Entry* entry = m_ppBuckets[GetBucket(character)]; entry != 0; entry = entry->m_pNext)
            {
                if (entry->m_usCharacter == character)
                    return true;
            }
            return false;
        }
        // Leaves the glyph alone when the character is not in the map
        bool Find(unsigned short character, TGUIFontGlyph*& glyph) const
        {
            for (Entry* entry = m_ppBuckets[GetBucket(character)]; entry != 0; entry = entry->m_pNext)
            {
                if (entry->m_usCharacter == character)
                {
                    glyph = entry->m_pGlyph;
                    return true;
                }
            }
            return false;
        }

        // Replaces the glyph of a character that is already in the map
        void Insert(const unsigned short& character, TGUIFontGlyph* const& glyph)
        {
            unsigned int bucket = GetBucket(character);
            Entry* previous = 0;
            for (Entry* entry = m_ppBuckets[bucket]; entry != 0; entry = entry->m_pNext)
            {
                if (entry->m_usCharacter == character)
                {
                    entry->m_pGlyph = glyph;
                    return;
                }
                previous = entry;
            }
            Entry* added = new Entry(character, glyph);
            if (previous != 0)
                previous->m_pNext = added;
            else
                m_ppBuckets[bucket] = added;
            m_iCount++;
        }
        bool Remove(const unsigned short& character)
        {
            unsigned int bucket = GetBucket(character);
            Entry* previous = 0;
            for (Entry* entry = m_ppBuckets[bucket]; entry != 0; entry = entry->m_pNext)
            {
                if (entry->m_usCharacter == character)
                {
                    if (previous != 0)
                        previous->m_pNext = entry->m_pNext;
                    else
                        m_ppBuckets[bucket] = entry->m_pNext;
                    entry->m_pNext = 0;
                    delete entry;
                    m_iCount--;
                    return true;
                }
                previous = entry;
            }
            return false;
        }

    private:
        int m_iCount;                           // +0x00
        int m_iBucketCount;                     // +0x04
        Entry** m_ppBuckets;                    // +0x08
    };

    TGUIFont();
    virtual ~TGUIFont();
    virtual TClass& GetClass() const;      // slot 0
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
    int GetSpacing() const;
    void SetFontHeight(int height);
    int GetFontHeight() const;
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
    int GetFontID() const;
    static void SetScale(float scaleX, float scaleY);
    static void __stdcall CharToString(unsigned short character, TCString& string);

protected:
    virtual const TArray<TGUIPropertySpec*>* GetPropertyInfoSet() const;       // slot 11
    virtual const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

private:
    TGUIFont(const TGUIFont& other);

    static TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static TArray<TGUIPropertySpec*>* ms_oPropertySet;
    static float ms_fScaleY;
    static float ms_fScaleX;

    TGUIInterface* m_pInterface;                // +0x10
    TPCString m_oName;                          // +0x14
    int m_iFontID;                              // +0x18
    TArray<short> m_oTextures;                  // +0x1C
    TNodeList<TGUITextureSection> m_oGlyphs;    // +0x2C
    GlyphMap m_oGlyphMap;                       // +0x3C name: guess
    int m_iFontHeight;                          // +0x48
    int m_iSpacing;                             // +0x4C

public:
    void AddGlyph(TGUIFontGlyph* glyph);
    void RemoveGlyph(TGUIFontGlyph* glyph);
    void AddTexture(short texture);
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
