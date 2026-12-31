// TGUIInterface: the lists of top level widgets and screens, the skus, and who uses a font.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIInterface.h"
#include "PPropertyReader.h"
#include "TGUITopLevelInfo.h"
#include "TGUIStyle.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"
#include "TNodeWrapper.h"

namespace Toshi {

// The widget of the name that goes with the state
TGUIWidget* TGUIInterface::FindTopLevelInstance(const TPCString& name, unsigned int state) const
{
    for (TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin(); it != m_oTopLevelInstances.End(); ++it) {
        if (name == it->m_pWidget->GetName() && it->m_oStates.GetTruth(state)) {
            return it->m_pWidget;
        }
    }
    return 0;
}

void TGUIInterface::AddTopLevelInstance(TGUIWidget* widget, TSumOfMinterms& states)
{
    widget->SetInterface(this);
    m_oTopLevelInstances.InsertTail(new TopLevelInfo(widget, states));
}

void TGUIInterface::DeleteAllTopLevelInstances()
{
    for (TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin(); it != m_oTopLevelInstances.End(); ++it) {
        delete it->m_pWidget;
    }
    m_oTopLevelInstances.DeleteAll();
}

void TGUIInterface::DeleteAllScreenInstances()
{
    for (TNodeList<TGUIWidget>::Iterator it = m_oScreenInstances.Begin(); it != m_oScreenInstances.End(); ++it) {
        it->SetInterface(0);
    }
    m_oScreenInstances.DeleteAll();
}

void TGUIInterface::AddSku(const TPCString& name)
{
    if (!m_oSkus.FindUnsorted(name).IsValid()) {
        m_oSkus.Add(name);
    }
}

void TGUIInterface::DeleteSku(const TPCString& name)
{
    TArray<TPCString>::Iterator it = m_oSkus.FindUnsorted(name);
    if (it.IsValid()) {
        m_oSkus.RemoveAt(it.m_index);
    }
}

// The caller deletes the list
TNodeList<TNodeWrapper<TGUIStyle> >* TGUIInterface::FindFontReferences(TGUIFont* font)
{
    TNodeList<TNodeWrapper<TGUIStyle> >* references = new TNodeList<TNodeWrapper<TGUIStyle> >;
    for (TNodeList<TGUIStyle>::Iterator it = m_oStyleInstances.Begin(); it != m_oStyleInstances.End(); ++it) {
        if (it->IsReferencingFont(font) == true) {
            references->InsertTail(new TNodeWrapper<TGUIStyle>(it.Get()));
        }
    }
    return references;
}

// The default buttons: device and doodad in the first value (1 joypad, 2 keyboard, 3 mouse), the actions in the second
void TGUIInterface::Create()
{
    m_oActionMap.Create();
    m_oActionMap.AddActionMapping(0x10001, 0x200);
    m_oActionMap.AddActionMapping(0x10002, 0x400);
    m_oActionMap.AddActionMapping(0x10003, 0x800);
    m_oActionMap.AddActionMapping(0x10004, 0x1000);
    m_oActionMap.AddActionMapping(0x10011, 0x200);
    m_oActionMap.AddActionMapping(0x10012, 0x400);
    m_oActionMap.AddActionMapping(0x10013, 0x800);
    m_oActionMap.AddActionMapping(0x10014, 0x1000);
    m_oActionMap.AddActionMapping(0x20072, 0x200);
    m_oActionMap.AddActionMapping(0x20075, 0x400);
    m_oActionMap.AddActionMapping(0x20077, 0x800);
    m_oActionMap.AddActionMapping(0x20074, 0x1000);
    m_oActionMap.AddActionMapping(0x20015, 0x200);
    m_oActionMap.AddActionMapping(0x20024, 0x400);
    m_oActionMap.AddActionMapping(0x20023, 0x800);
    m_oActionMap.AddActionMapping(0x20022, 0x1000);
    m_oActionMap.AddActionMapping(0x10009, 0x2);
    m_oActionMap.AddActionMapping(0x1000b, 0x1);
    m_oActionMap.AddActionMapping(0x1000b, 0x10000);
    m_oActionMap.AddActionMapping(0x3000b, 0x2000);
    m_oActionMap.AddActionMapping(0x30001, 0x4000);
    m_oActionMap.AddActionMapping(0x30002, 0x8000);
    m_oActionMap.AddActionMapping(0x2003d, 0x1);
    m_oActionMap.AddActionMapping(0x20020, 0x1);
    m_oActionMap.AddActionMapping(0x2006a, 0x1);
    m_oActionMap.AddActionMapping(0x20012, 0x2);
    m_oActionMap.AddActionMapping(0x20005, 0x2);
}

// The names in defines are known to the #ifdef lines of the file
bool TGUIInterface::LoadDefinitionFile(const TCString& fileName, const TArray<TPCString>& defines)
{
    if (!m_pPropertyReader->Open(fileName)) {
        return false;
    }
    for (TArray<TPCString>::Iterator it = const_cast<TArray<TPCString>&>(defines).Begin(); it.IsValid(); ++it) {
        m_pPropertyReader->GetLexer()->Define((*it)->GetString(0));
    }
    if (!m_pPropertyReader->Load()) {
        return false;
    }
    m_pPropertyReader->Close();
    return true;
}

void TGUIInterface::DeleteTopLevelInstance(TGUIWidget* widget, const TSumOfMinterms& states)
{
    for (TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin(); it != m_oTopLevelInstances.End(); ++it) {
        if (it->m_pWidget == widget && it->m_oStates == states) {
            TopLevelInfo* info = it.Get();
            m_oTopLevelInstances.Remove(info);
            delete info->m_pWidget;
            delete info;
            return;
        }
    }
}

struct TextureSectionSearch
{
    TNodeList<TNodeWrapper<TObject> >* m_pReferences;
    TGUITextureSection* m_pSection;
};

// A filter for RecurseTree: collects the widgets that show the section
static bool __stdcall f10010000(TGUIWidget* widget, void* data)
{
    TextureSectionSearch* search = static_cast<TextureSectionSearch*>(data);
    if (widget->IsReferencingTextureSection(search->m_pSection)) {
        search->m_pReferences->InsertTail(new TNodeWrapper<TObject>(widget));
    }
    return true;
}

TNodeList<TNodeWrapper<TObject> >* TGUIInterface::FindTextureSectionReferences(TGUITextureSection* section)
{
    TNodeList<TNodeWrapper<TObject> >* references = new TNodeList<TNodeWrapper<TObject> >;
    for (TNodeList<TGUIStyle>::Iterator style = m_oStyleInstances.Begin(); style != m_oStyleInstances.End(); ++style) {
        if (style->IsReferencingTextureSection(section) == true) {
            references->InsertTail(new TNodeWrapper<TObject>(style.Get()));
        }
    }
    TextureSectionSearch search;
    search.m_pReferences = references;
    search.m_pSection = section;
    for (TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin(); it != m_oTopLevelInstances.End(); ++it) {
        it->m_pWidget->RecurseTree(0, 0, f10010000, &search);
    }
    return references;
}

struct StyleSearch
{
    TNodeList<TGUIInterface::TopLevelInfo>* m_pReferences;
    TGUIStyle* m_pStyle;
    TSumOfMinterms m_oStates;
};

// A filter for RecurseTree: collects the widgets that use the style
static bool __stdcall f1000ff90(TGUIWidget* widget, void* data)
{
    StyleSearch* search = static_cast<StyleSearch*>(data);
    if (widget->GetStyle() == search->m_pStyle) {
        search->m_pReferences->InsertTail(new TGUIInterface::TopLevelInfo(widget, search->m_oStates));
    }
    return true;
}

TNodeList<TGUIInterface::TopLevelInfo>* TGUIInterface::FindStyleReferences(TGUIStyle* style)
{
    TNodeList<TopLevelInfo>* references = new TNodeList<TopLevelInfo>;
    StyleSearch search;
    search.m_pReferences = references;
    search.m_pStyle = style;
    for (TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin(); it != m_oTopLevelInstances.End(); ++it) {
        search.m_oStates = it->m_oStates;
        it->m_pWidget->RecurseTree(0, 0, f1000ff90, &search);
    }
    return references;
}

} // namespace Toshi
