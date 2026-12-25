// Z:\Toshi\Source\TGUI - TGUITextComponent. The original file name is not in the binary's strings.
// Paint and InitialiseStatic (which fills in ms_component_info) are still to do.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUITextComponent.h"
#include "TGUIComponentInfo.h"
#include "TGUIComponentCache.h"
#include "TGUIDisplayContext.h"
#include "TGUIFormattedText.h"
#include "TGUIRectangle.h"
#include "TSystem.h"
#include "TGUIInterface.h"

namespace Toshi {

TGUIComponentInfo TGUITextComponent::ms_component_info;

TGUITextComponent::TGUITextComponent(const TGUITextComponent& other)
    : TGUIComponent(other)
{
    CopyElements(&m_oText, &other.m_oText, 1);
}

TGUITextComponent::~TGUITextComponent()
{
}

TGUITextComponent* TGUITextComponent::Clone() const
{
    return new TGUITextComponent(*this);
}

// A maximum width of -1 means there is no room for any text
bool TGUITextComponent::GetPreferredSize(PPropertyValue* value, int& width, int& height,
                                         short maxWidth, short maxHeight) const
{
    if (maxWidth == -1) {
        width = 0;
        height = 0;
        return false;
    }
    m_oText.FormatText(value, width, height, maxWidth, maxHeight, 0);
    return true;
}

TGUIElement* TGUITextComponent::GetElements()
{
    return &m_oText;
}

const TGUIComponentInfo* TGUITextComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TClass TGUITextComponent::m_sClass("TGUITextComponent", &TGUIComponent::m_sClass, TGUITextComponent::CreateObject,
                                   TGUITextComponent::CreateObjectInPlace, TGUITextComponent::InitialiseStatic,
                                   TGUITextComponent::DeinitialiseStatic, 0x10000);

TClass& TGUITextComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUITextComponent::DeinitialiseStatic()
{
}

TObject* __stdcall TGUITextComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUITextComponent;
}

TObject* __stdcall TGUITextComponent::CreateObject()
{
    return new TGUITextComponent;
}

// The formatted text is made once and kept in the cache
void TGUITextComponent::Paint(TGUIDisplayContext* context, PPropertyValue* value, const TGUIRectangle& rect, TGUIComponentCache* cache) const
{
    if (rect.m_iWidth > 0 && rect.m_iHeight > 0) {
        TGUIFormattedText* text = static_cast<TGUIFormattedText*>(cache->GetData(this));
        if (text == 0) {
            text = BuildCache(value, cache->m_oBBox);
            cache->SetData(this, text);
        }
        context->DrawFormattedText(*text, rect.m_iX, rect.m_iY, rect.m_iWidth, rect.m_iHeight);
    }
}

void __stdcall TGUITextComponent::InitialiseStatic()
{
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("text"));
    ms_component_info.SetComponentName(TSystem::GetCStringPool()->Get("TGUITextComponent"));
    ms_component_info.SetComponentLabel(TSystem::GetCStringPool()->Get("Multiline Text"));
    TGUIInterface::AddComponentClass(&ms_component_info);
}

// The text broken into lines that fit into the box
TGUIFormattedText* TGUITextComponent::BuildCache(PPropertyValue* value, const TGUIRectangle& rect) const
{
    TGUIFormattedText* text = new TGUIFormattedText;
    int width = rect.m_iWidth;
    int height = rect.m_iHeight;
    m_oText.FormatText(value, width, height, rect.m_iWidth, rect.m_iHeight, text);
    return text;
}

void TGUITextComponent::DestroyCache(void* cache) const
{
    delete static_cast<TGUIFormattedText*>(cache);
}

} // namespace Toshi
