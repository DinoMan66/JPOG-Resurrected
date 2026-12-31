// Toshi::TGUIElement - one drawable piece of a GUI component: a texture section, or a font with a label
// (TGuiInterface.dll). The element is an array item of 0x24 bytes inside its component. The setters
// return the element so they can be chained.
// ElementType: the names are our own, taken from what ChangeType does with each value.
// Fill: the real enumerators are not recovered yet.
#ifndef TGUIELEMENT_H
#define TGUIELEMENT_H
#include "TGUIAPI.h"
#include "TPString.h"
#include "TLString.h"
#include "TObject.h"
#include "TGUIAlignment.h"
#include "TGUIColour.h"
#include "TGUIMemory.h"

class PProperties;
class PPropertyValue;

namespace Toshi {

class TGUIDisplayContext;
class TGUIFont;
class TGUIFormattedText;
class TGUIInterface;
class TGUIRectangle;
class TGUITextureSection;

class TGUI_API TGUIElement
{
public:
    enum ElementType
    {
        ELEMENT_NONE = 0,
        ELEMENT_TEXTURE = 1,    // m_pTextureSection is valid
        ELEMENT_TEXT = 2,       // m_pFont and the label are valid
        ELEMENT_SOLID = 3       // only the colour (DeserialiseSolid)
    };

    enum Fill
    {
        FILL_NONE = 0,          // names: string (the values of "fillx" in a definition file)
        FILL_REPEAT = 1,        // the default
        FILL_STRETCH = 2
    };

    TGUIElement();
    TGUIElement(const TGUIElement& other);
    ~TGUIElement();

    // Elements live in the GUI's own memory pile (see TGUIMemory.h)
    static void* operator new(size_t size) { return TGUINew(size); }
    static void* operator new(size_t size, void* memory) { return memory; }
    static void* operator new[](size_t size) { return TGUINew(size); }
    static void operator delete(void* memory) { TGUIDelete(memory); }
    static void operator delete[](void* memory) { TGUIDelete(memory); }
    TGUIElement& operator=(const TGUIElement& other);

    static const TPCString& GetElementTypeName(ElementType type);
    static int GetElementTypeCount();
    static void __stdcall InitialiseStatic();
    bool Serialise(PProperties* properties);
    static void DeinitialiseStatic();

    TGUIElement& Reset();
    void ChangeType(ElementType type);
    bool IsDefined() const;
    void GetPreferredSize(PPropertyValue* value, int& width, int& height) const;
    void FormatText(PPropertyValue* value, int& width, int& height, int maxWidth, int maxHeight,
                    TGUIFormattedText* text) const;
    bool Deserialise(TGUIInterface* gui, const PProperties* properties);
    bool DeserialiseSolid(TGUIInterface* gui, const PProperties* properties);
    bool DeserialiseTexture(TGUIInterface* gui, const PProperties* properties);
    bool DeserialiseLabel(TGUIInterface* gui, const PProperties* properties);

#ifdef TGUIELEMENT_TYPE_INLINED     // TGUIComponent::Serialise reads the parameter in place too
    int GetParameterID() const { return m_iParameter - 1; }
#else
    int GetParameterID() const;
#endif
    const TClass* GetParameterType() const;
#ifdef TGUIELEMENT_TYPE_INLINED     // TGUIComponent::Serialise reads the member itself
    ElementType GetElementType() const { return m_eType; }
#else
    ElementType GetElementType() const;
#endif
    Fill GetFillX() const;
    Fill GetFillY() const;
    TGUIAlignment GetAlignX() const;
    TGUIAlignment GetAlignY() const;
    const TGUIColour& GetColour() const;
    const TGUIFont* GetFont() const;
    const TLString& GetLabel() const;
    const TGUITextureSection* GetTextureSection() const;

    TGUIElement& SetFillX(Fill fill);
    TGUIElement& SetFillY(Fill fill);
    TGUIElement& SetAlignX(TGUIAlignment align);
    TGUIElement& SetAlignY(TGUIAlignment align);
    TGUIElement& SetParameter(int id);
    TGUIElement& SetColour(const TGUIColour& colour);
    TGUIElement& SetFont(const TGUIFont* font);
    TGUIElement& SetTextureSection();
    TGUIElement& SetTextureSection(const TGUITextureSection* section);
    TGUIElement& SetLabel(const TLString& label);

protected:
    void PaintTextureSection(TGUIDisplayContext* context, const TGUITextureSection* section, const TGUIRectangle* rect,
                             const TGUIColour& colour) const;
    TLString& GetLabelInternal();
    void Assign(const TGUIElement& other);

private:
    friend class TGUIComponent;     // TGUIComponent::IsReferencingFont reads the members directly

    TLString& Label() { return *reinterpret_cast<TLString*>(m_abLabel); }
    const TLString& Label() const { return *reinterpret_cast<const TLString*>(m_abLabel); }

    // The label, or the value of the parameter that replaces it. name: guess (GetPreferredSize and FormatText have it inlined)
    inline TLString GetText(PPropertyValue* values) const;

    static const char* ms_csaElementTypeNameStr[];
    static TPCString* ms_saElementTypeName;
    static int ms_iElementTypeCount;

    ElementType m_eType;                // +0x00
    int m_iParameter;                   // +0x04 parameter id plus one; zero means none
    TGUIAlignment m_eAlignX;            // +0x08
    Fill m_eFillX;                      // +0x0C
    TGUIAlignment m_eAlignY;            // +0x10
    Fill m_eFillY;                      // +0x14
    TGUIColour m_oColour;               // +0x18
    union {
        const TGUITextureSection* m_pTextureSection;
        const TGUIFont* m_pFont;
    };                                  // +0x1C
    // +0x20: a TLString that only exists while the type is ELEMENT_TEXT. ChangeType constructs and destroys
    // it by hand, so it is raw storage here and not a member the constructor would initialise.
    unsigned char m_abLabel[sizeof(TLString)];

public:
    void Paint(TGUIDisplayContext*, const PPropertyValue*, const TGUIRectangle*) const;

public:
    void Paint(TGUIDisplayContext*, const PPropertyValue*, const TGUIRectangle*, const TGUIRectangle*, const TGUIColour&) const;
};

} // namespace Toshi
#endif
