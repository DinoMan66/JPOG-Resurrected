// Toshi::TGUIInterface (TGuiInterface.dll): the GUI system's root object. It owns the factories that create
// textures, fonts and sounds, the lists of everything loaded from the GUI definition files (styles, top-level
// widgets, screens, texture sections, fonts, SKU names) and the screen that receives input by default.
// Only the accessors are written so far; the members whose purpose is unknown keep offset names.
// Layout (from the accessors): the lists are 0x10 bytes each, one after the other from +0x20.
#ifndef TGUIINTERFACE_H
#define TGUIINTERFACE_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TArray.h"
#include "TNodeList.h"
#include "TManagedPtr.h"
#include "TPString.h"
#include "TCString.h"
#include "TGUIActionMap.h"

class PPropertyBlock;
class PPropertyReader;
class PPropertyReaderParseError;
class PPropertyWriter;

namespace Toshi {

class TKernelInterface;
class TGUITextureFactory;
class TGUIFontFactory;
class TGUISoundFactory;
class TGUIScreen;
class TGUIStyle;
class TGUIWidget;
class TGUIFont;
class TGUIWidgetInfo;
class TGUILayoutInfo;
class TGUIComponentInfo;
class TGUITextureSection;
class TSumOfMinterms;
template <class T> class TNodeWrapper;

class TGUI_API TGUIInterface : public TObject, public TRefCountBase
{
private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    struct TopLevelInfo;

    void AddTopLevelInstance(TGUIWidget* widget, TSumOfMinterms& states);
    void DeleteAllTopLevelInstances();
    void DeleteAllScreenInstances();
    void AddSku(const TPCString& name);
    void DeleteSku(const TPCString& name);
    TNodeList<TopLevelInfo>* FindStyleReferences(TGUIStyle* style);
    TNodeList<TNodeWrapper<TGUIStyle> >* FindFontReferences(TGUIFont* font);
    TNodeList<TNodeWrapper<TObject> >* FindTextureSectionReferences(TGUITextureSection* section);
    void DeleteTopLevelInstance(TGUIWidget* widget, const TSumOfMinterms& states);

    void Error(const TCString& message);
    void Error(const TCString& first, const TCString& second);
    void Error(const TWString& message);
    void Error(const TWString& first, const TWString& second);

    // an error object carrying two strings; what each string holds is not known yet (nothing in the
    // binary constructs one). Its copy constructor, assignment and destructor are the implicit ones.
    // exported as a class: the implicit copy constructor, assignment and destructor are in the DLL
    class TGUI_API RuntimeError
    {
    public:
        RuntimeError(const TWString& first, const TWString& second) : m_oFirst(first), m_oSecond(second) {}

        TWString m_oFirst;
        TWString m_oSecond;
    };

    TGUIInterface();
    virtual ~TGUIInterface();
    virtual TClass& GetClass() const;

    TKernelInterface* GetKernelInterface() const;
    // In-class inline: AGUISystem's constructor writes the member in place
    void SetKernelInterface(TKernelInterface* kernel) { m_pKernelInterface = kernel; }
    TGUIScreen* GetDefaultScreen() const;
    TGUIActionMap* GetActionMap() { return &m_oActionMap; }     // inline: TGUIScreen::NotifyInputEvent has it expanded
    TEmitter<TGUIInterface, RuntimeError>& GetErrorEmitter() { return m_oErrorEmitter; }   // name: guess; inline: AGUISystem's constructor connects to it in place
    void SetDefaultScreen(TGUIScreen* screen);

    TGUITextureFactory* GetTextureFactory() const;
    TGUIFontFactory* GetFontFactory() const;
    TGUISoundFactory* GetSoundFactory() const;
    void SetTextureFactory(TGUITextureFactory* factory);
    void SetFontFactory(TGUIFontFactory* factory);
    void SetSoundFactory(TGUISoundFactory* factory);

    const TArray<TPCString>& GetSkuArray() const;
    void DeleteAllSkus();
    TGUIFont* FindFont(const TPCString& name) const;
    TGUIWidgetInfo* FindWidgetClass(const TPCString& name);
    TGUILayoutInfo* FindLayoutClass(const TPCString& name);
    TGUIComponentInfo* FindComponentClass(const TPCString& name);
    short FindTexture(const TPCString& name) const;
    TGUITextureSection* FindTextureSection(const TPCString& name) const;
    TGUIWidget* FindTopLevelInstance(const TPCString& name, unsigned int index) const;
    TGUIStyle* FindStyleInstance(const TPCString& name) const;
    const TNodeList<TGUIFont>& GetFontList() const;
    const TNodeList<TGUITextureSection>& GetTextureSectionList() const;
    const TNodeList<TGUIWidget>& GetScreenInstanceList() const;
    const TNodeList<TopLevelInfo>& GetTopLevelInstanceList() const;
    const TNodeList<TGUIStyle>& GetStyleInstanceList() const;

    TGUITextureSection* AddTextureSection(TGUITextureSection* section);
    void AddStyleInstance(TGUIStyle* style);
    void DeleteFont(TGUIFont* font);
    void DeleteStyleInstance(TGUIStyle* style);
    void DeleteTextureSection(TGUITextureSection* section);
    void AddDefinitionBlock(TManagedPtr<PPropertyBlock> block);
    void Create();
    bool LoadDefinitionFile(const TCString& fileName);
    bool LoadDefinitionFile(const TCString& fileName, const TArray<TPCString>& defines);
    bool SaveDefinitionFile(const TCString& fileName);
    TGUIStyle* NewStyleInstance(const TGUIWidgetInfo* info, const TPCString& name, const TClass* type);
    void AddScreenInstance(TGUIScreen* screen);
    void AddFont(TGUIFont* font);
    void DeleteScreenInstance(TGUIScreen* screen);
    void DeleteAllFonts();
    void DeleteAllTextureSections();
    void DeleteAllStyleInstances();

    static TClass m_sClass;

    static void AddWidgetClass(TGUIWidgetInfo& info);
    static void AddLayoutClass(TGUILayoutInfo* info);
    static void AddComponentClass(TGUIComponentInfo* info);
    static const TNodeList<TGUIComponentInfo>& GetComponentClassList();
    static const TNodeList<TGUILayoutInfo>& GetLayoutClassList();
    static const TNodeList<TGUIWidgetInfo>& GetWidgetClassList();

protected:
    static bool __stdcall OnReaderError(TGUIInterface* gui, PPropertyReader* reader, PPropertyReaderParseError* error);

private:
    static TNodeList<TGUIComponentInfo> ms_oComponentClasses;
    static TNodeList<TGUILayoutInfo> ms_oLayoutClasses;
    static TNodeList<TGUIWidgetInfo> ms_oWidgetClasses;
    static bool ms_bStaticInitialised;

    TKernelInterface* m_pKernelInterface;               // +0x08
    PPropertyReader* m_pPropertyReader;                 // +0x0C
    PPropertyWriter* m_pPropertyWriter;                 // +0x10
    TGUITextureFactory* m_pTextureFactory;              // +0x14
    TGUIFontFactory* m_pFontFactory;                    // +0x18
    TGUISoundFactory* m_pSoundFactory;                  // +0x1C
    TNodeList<TGUIStyle> m_oStyleInstances;             // +0x20
    TNodeList<TopLevelInfo> m_oTopLevelInstances;       // +0x30
    TNodeList<TGUIWidget> m_oScreenInstances;           // +0x40
    TNodeList<TGUITextureSection> m_oTextureSections;   // +0x50
    TNodeList<TGUIFont> m_oFonts;                       // +0x60
    TArray<TPCString> m_oSkus;                          // +0x70
    TGUIScreen* m_pDefaultScreen;                       // +0x80
    TGUIActionMap m_oActionMap;                         // +0x84
    TListener<TGUIInterface, PPropertyReader, PPropertyReaderParseError> m_oReaderErrorListener;    // +0x118 name: guess
    TEmitter<TGUIInterface, RuntimeError> m_oErrorEmitter;      // +0x12C name: caller (Error)
};

} // namespace Toshi
#endif
