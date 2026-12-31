// Z:\Toshi\Source\TGUI - TGUIInterface. The original file name is not in the binary's strings.
// Only the accessors are written so far.
#define TGUIINTERFACE_EXPORTS
#include "TGUIInterface.h"
#include "TGUIFont.h"
#include "TGUITextureSection.h"
#include "TGUIStyle.h"
#include "TGUITextureFactory.h"
#include "TGUIWidgetInfo.h"
#include "TGUILayoutInfo.h"
#include "TGUIComponentInfo.h"
#include "TGUIElement.h"
#include "TNewDelete.h"
#include "TGUIScreen.h"
#include "TGUIFontFactory.h"
#include "PPropertyReader.h"
#include "PPropertyWriter.h"
#include "PPropertyBlock.h"

namespace Toshi {

TNodeList<TGUIComponentInfo> TGUIInterface::ms_oComponentClasses;
TNodeList<TGUILayoutInfo> TGUIInterface::ms_oLayoutClasses;
TNodeList<TGUIWidgetInfo> TGUIInterface::ms_oWidgetClasses;
bool TGUIInterface::ms_bStaticInitialised;

void TGUIInterface::AddWidgetClass(TGUIWidgetInfo& info)
{
    ms_oWidgetClasses.InsertHead(&info);
}

void TGUIInterface::AddLayoutClass(TGUILayoutInfo* info)
{
    ms_oLayoutClasses.InsertHead(info);
}

void TGUIInterface::AddComponentClass(TGUIComponentInfo* info)
{
    ms_oComponentClasses.InsertHead(info);
}

TGUIWidgetInfo* TGUIInterface::FindWidgetClass(const TPCString& name)
{
    for (TNodeList<TGUIWidgetInfo>::Iterator it = ms_oWidgetClasses.Begin(); it != ms_oWidgetClasses.End(); ++it)
    {
        if (name == it->GetWidgetName())
            return it.Get();
    }
    return 0;
}

TGUILayoutInfo* TGUIInterface::FindLayoutClass(const TPCString& name)
{
    for (TNodeList<TGUILayoutInfo>::Iterator it = ms_oLayoutClasses.Begin(); it != ms_oLayoutClasses.End(); ++it)
    {
        if (name == it->GetLayoutName())
            return it.Get();
    }
    return 0;
}

TGUIComponentInfo* TGUIInterface::FindComponentClass(const TPCString& name)
{
    for (TNodeList<TGUIComponentInfo>::Iterator it = ms_oComponentClasses.Begin(); it != ms_oComponentClasses.End(); ++it)
    {
        if (name == it->GetComponentName())
            return it.Get();
    }
    return 0;
}

const TNodeList<TGUIComponentInfo>& TGUIInterface::GetComponentClassList()
{
    return ms_oComponentClasses;
}

const TNodeList<TGUILayoutInfo>& TGUIInterface::GetLayoutClassList()
{
    return ms_oLayoutClasses;
}

const TNodeList<TGUIWidgetInfo>& TGUIInterface::GetWidgetClassList()
{
    return ms_oWidgetClasses;
}

TKernelInterface* TGUIInterface::GetKernelInterface() const
{
    return m_pKernelInterface;
}

TGUIScreen* TGUIInterface::GetDefaultScreen() const
{
    return m_pDefaultScreen;
}

void TGUIInterface::SetDefaultScreen(TGUIScreen* screen)
{
    m_pDefaultScreen = screen;
}

TGUITextureFactory* TGUIInterface::GetTextureFactory() const
{
    return m_pTextureFactory;
}

TGUIFontFactory* TGUIInterface::GetFontFactory() const
{
    return m_pFontFactory;
}

TGUISoundFactory* TGUIInterface::GetSoundFactory() const
{
    return m_pSoundFactory;
}

void TGUIInterface::SetTextureFactory(TGUITextureFactory* factory)
{
    m_pTextureFactory = factory;
}

void TGUIInterface::SetFontFactory(TGUIFontFactory* factory)
{
    m_pFontFactory = factory;
}

void TGUIInterface::SetSoundFactory(TGUISoundFactory* factory)
{
    m_pSoundFactory = factory;
}

const TArray<TPCString>& TGUIInterface::GetSkuArray() const
{
    return m_oSkus;
}

void TGUIInterface::DeleteAllSkus()
{
    m_oSkus.Clear();
}

TGUIFont* TGUIInterface::FindFont(const TPCString& name) const
{
    for (TNodeList<TGUIFont>::Iterator it = m_oFonts.Begin(); it != m_oFonts.End(); ++it)
    {
        if (name == it->GetName())
            return it.Get();
    }
    return 0;
}

short TGUIInterface::FindTexture(const TPCString& name) const
{
    return m_pTextureFactory->GetTextureID(name);
}

const TNodeList<TGUIFont>& TGUIInterface::GetFontList() const
{
    return m_oFonts;
}

const TNodeList<TGUITextureSection>& TGUIInterface::GetTextureSectionList() const
{
    return m_oTextureSections;
}

const TNodeList<TGUIWidget>& TGUIInterface::GetScreenInstanceList() const
{
    return m_oScreenInstances;
}

const TNodeList<TGUIInterface::TopLevelInfo>& TGUIInterface::GetTopLevelInstanceList() const
{
    return m_oTopLevelInstances;
}

const TNodeList<TGUIStyle>& TGUIInterface::GetStyleInstanceList() const
{
    return m_oStyleInstances;
}

TGUITextureSection* TGUIInterface::AddTextureSection(TGUITextureSection* section)
{
    m_oTextureSections.InsertTail(section);
    return section;
}

void TGUIInterface::AddStyleInstance(TGUIStyle* style)
{
    m_oStyleInstances.InsertTail(style);
}

void TGUIInterface::DeleteFont(TGUIFont* font)
{
    m_oFonts.Remove(font);
    delete font;
}

void TGUIInterface::DeleteStyleInstance(TGUIStyle* style)
{
    m_oStyleInstances.Remove(style);
    delete style;
}

// name: guess (high) - the class-tree visitor that sets up each GUI class's static data
static bool __stdcall InitialiseClassStatic(TClass* cls, void* data)
{
    cls->InitialiseStatic();
    return true;
}

// Sets up the element tables and the static data of every widget, style, layout and component class, once
void __stdcall TGUIInterface::InitialiseStatic()
{
    // One block under the test: the original jumps over it to the one exit.
    if (ms_bStaticInitialised != true) {
        TGUIElement::InitialiseStatic();
        ((TClass*)TClass::Find("TGUIDeserialisable", 0))->RecurseTree(0, 0, InitialiseClassStatic, 0);
        ((TClass*)TClass::Find("TGUIComponent", 0))->RecurseTree(0, 0, InitialiseClassStatic, 0);
        ms_bStaticInitialised = true;
    }
}

void __stdcall TGUIInterface::DeinitialiseStatic()
{
    TGUIElement::DeinitialiseStatic();
}

TClass TGUIInterface::m_sClass("TGUIInterface", &TObject::m_sClass, TGUIInterface::CreateObject, TGUIInterface::CreateObjectInPlace,
                               TGUIInterface::InitialiseStatic, TGUIInterface::DeinitialiseStatic, 0x10000);

TObject* __stdcall TGUIInterface::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIInterface;
}

TObject* __stdcall TGUIInterface::CreateObject()
{
    return new TGUIInterface;
}

TClass& TGUIInterface::GetClass() const
{
    return m_sClass;
}

TGUIStyle* TGUIInterface::FindStyleInstance(const TPCString& name) const
{
    for (TNodeList<TGUIStyle>::Iterator it = m_oStyleInstances.Begin(); it != m_oStyleInstances.End(); ++it) {
        if (it->GetName() == name) {
            return it.Get();
        }
    }
    return 0;
}

TGUITextureSection* TGUIInterface::FindTextureSection(const TPCString& name) const
{
    for (TNodeList<TGUITextureSection>::Iterator it = m_oTextureSections.Begin(); it != m_oTextureSections.End(); ++it) {
        if (it->GetName() == name) {
            return it.Get();
        }
    }
    return 0;
}

void TGUIInterface::AddDefinitionBlock(TManagedPtr<PPropertyBlock> block)
{
    m_pPropertyReader->AddDefinitionBlock(block);
    m_pPropertyWriter->AddDefinitionBlock(block);
}

bool TGUIInterface::LoadDefinitionFile(const TCString& fileName)
{
    if (!m_pPropertyReader->Open(fileName)) {
        return false;
    }
    if (!m_pPropertyReader->Load()) {
        return false;
    }
    m_pPropertyReader->Close();
    return true;
}

// The same with names that are defined for the file's conditional parts
bool TGUIInterface::LoadDefinitionFile(const TCString& fileName, const TArray<TPCString>& defines)
{
    if (!m_pPropertyReader->Open(fileName)) {
        return false;
    }
    for (TArray<TPCString>::Iterator it = const_cast<TArray<TPCString>&>(defines).Begin(); it.IsValid(); ++it) {
        m_pPropertyReader->GetLexer()->Define(it->GetCString().GetString(0));
    }
    if (!m_pPropertyReader->Load()) {
        return false;
    }
    m_pPropertyReader->Close();
    return true;
}

bool TGUIInterface::SaveDefinitionFile(const TCString& fileName)
{
    bool saved = true;
    if (m_pPropertyWriter->Open(TWString(fileName)) == false) {
        return false;
    }
    if (!m_pPropertyWriter->Save()) {
        saved = false;
    }
    m_pPropertyWriter->Close();
    return saved;
}

void TGUIInterface::AddScreenInstance(TGUIScreen* screen)
{
    screen->SetInterface(this);
    screen->SetVisible(true);
    m_oScreenInstances.InsertTail(screen);
}

void TGUIInterface::AddFont(TGUIFont* font)
{
    m_oFonts.InsertTail(font);
    font->SetFontID(m_pFontFactory->GetFontID(font->GetName()));
    font->SetInterface(this);
}

// The screen itself is not deleted
void TGUIInterface::DeleteScreenInstance(TGUIScreen* screen)
{
    for (TNodeList<TGUIWidget>::Iterator it = m_oScreenInstances.Begin(); it != m_oScreenInstances.End(); ++it) {
        if (it == screen) {
            it->SetInterface(0);
            m_oScreenInstances.Remove(it.Get());
            return;
        }
    }
}

void TGUIInterface::DeleteTextureSection(TGUITextureSection* section)
{
    for (TNodeList<TGUITextureSection>::Iterator it = m_oTextureSections.Begin(); it != m_oTextureSections.End(); ++it) {
        if (it == section) {
            m_oTextureSections.Remove(it.Get());
            delete it.Get();
            break;
        }
    }
}

void TGUIInterface::DeleteAllFonts()
{
    m_oFonts.DeleteAll();
}

void TGUIInterface::DeleteAllTextureSections()
{
    m_oTextureSections.DeleteAll();
}

void TGUIInterface::DeleteAllStyleInstances()
{
    m_oStyleInstances.DeleteAll();
}

} // namespace Toshi
