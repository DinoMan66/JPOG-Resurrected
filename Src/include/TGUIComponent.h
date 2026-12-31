// Toshi::TGUIComponent (TGuiInterface.dll): base class of the parts a GUI style is built from
// (frame, icon, text, horizontal and vertical triplet). A component sits in a style state's list.
// Vtable: [0] GetClass [1] Delete [2] destructor [3] Clone [4] Deserialise [5] Serialise
//         [6] GetPreferredSize [7] GetComponentInfo [8] GetElements [9] Paint
//         [10] NotifyElementsChanged [11] DestroyCache
#ifndef TGUICOMPONENT_H
#define TGUICOMPONENT_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TNodeList.h"
#include "TGUIMemory.h"
#include "TPString.h"

class PProperties;
class PPropertyValue;

#ifdef TGUICOMPONENT_FUNCTIONS_INLINED
#include "TGUIFunction.h"
#include "TGUIRectangle.h"
#include "TMath.h"
#endif
namespace Toshi {

class TGUIComponentCache;
class TGUIComponentInfo;
class TGUIDisplayContext;
class TGUIElement;
class TGUIFont;
class TGUIFunction;
class TGUIRectangle;
class TGUIStyle;
class TGUITextureSection;

class TGUI_API TGUIComponent : public TObject, public TNodeList<TGUIComponent>::TNode
{
public:
    friend class TGUIStyle;     // TGUIStyle::Paint paints the components

    TGUIComponent();
    virtual ~TGUIComponent();

    virtual TClass& GetClass() const;                                                   // slot 0
    virtual TGUIComponent* Clone() const = 0;                                           // slot 3
    virtual bool Deserialise(const PProperties* properties, TGUIStyle* style);          // slot 4
    virtual bool Serialise(PProperties* properties, TGUIStyle* style);                  // slot 5
    virtual bool GetPreferredSize(PPropertyValue* value, int& width, int& height,
                                  short maxWidth, short maxHeight) const = 0;           // slot 6

protected:
    virtual const TGUIComponentInfo* GetComponentInfo() const = 0;                      // slot 7

public:
    virtual TGUIElement* GetElements() = 0;                                             // slot 8

protected:
    virtual void Paint(TGUIDisplayContext* context, PPropertyValue* value, const TGUIRectangle& rect,
                       TGUIComponentCache* cache) const = 0;                            // slot 9

public:
    virtual void NotifyElementsChanged();                                               // slot 10
    virtual void DestroyCache(void* cache) const;                                       // slot 11

    TGUIElement& GetElement(int index);
    TGUIElement& GetElement(const TPCString& name);
    int FindElementName(const TPCString& name) const;

    void GetMargins(int& left, int& right, int& top, int& bottom);
    void SetMargins(int left, int right, int top, int bottom);
    bool IsReferencingTextureSection(const TGUITextureSection* section) const;
    bool IsReferencingFont(const TGUIFont* font) const;
    int GetMarginLeft() const { return m_cMarginLeft; }
    int GetMarginRight() const { return m_cMarginRight; }
    int GetMarginTop() const { return m_cMarginTop; }
    int GetMarginBottom() const { return m_cMarginBottom; }
    int GetMarginWidth() const { return GetMarginLeft() + GetMarginRight(); }      // name: guess
    int GetMarginHeight() const { return GetMarginTop() + GetMarginBottom(); }     // name: guess
    void SetMarginLeft(int margin);
    void SetMarginRight(int margin);
    void SetMarginTop(int margin);
    void SetMarginBottom(int margin);

    static TClass m_sClass;

    // Components live in the GUI's own memory pile (see TGUIMemory.h)
    static void* operator new(size_t size) { return TGUINew(size); }
    static void* operator new(size_t size, void* memory) { return memory; }
    static void* operator new[](size_t size) { return TGUINew(size); }
    static void operator delete(void* memory) { TGUIDelete(memory); }
    static void operator delete[](void* memory) { TGUIDelete(memory); }

protected:
    TGUIComponent(const TGUIComponent& other);
    int ComputeAlphaFunction(float time) const;
    void ComputeSizeFunction(float time, TGUIRectangle& rect) const;
    void CopyElements(TGUIElement* destination, const TGUIElement* source, int count);

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

    signed char m_cMarginLeft;          // +0x10
    signed char m_cMarginRight;         // +0x11
    signed char m_cMarginTop;           // +0x12
    signed char m_cMarginBottom;        // +0x13
protected:
    // owned; cloned by the copy constructor, deleted by the destructor
    TGUIFunction* m_apFunctions[2];     // +0x14 the alpha and the size over time (ComputeAlphaFunction, ComputeSizeFunction)
};

#ifdef TGUICOMPONENT_FUNCTIONS_INLINED     // TGUIComponent.cpp, and the components whose Paint has them inlined
inline int TGUIComponent::ComputeAlphaFunction(float time) const
{
    int alpha = (unsigned char)(m_apFunctions[0]->Compute(time) * 255.0f);
    TMath::Clip(alpha, 0, 255);
    return alpha;
}

// A square of the size at the time, centred on the origin
inline void TGUIComponent::ComputeSizeFunction(float time, TGUIRectangle& rect) const
{
    int size = (int)m_apFunctions[1]->Compute(time);
    rect.m_iX = -size / 2;
    rect.m_iY = -size / 2;
    rect.m_iWidth = size;
    rect.m_iHeight = size;
}
#endif

} // namespace Toshi
#endif
