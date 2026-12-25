// Z:\Toshi\Source\TGUI - TGUIFrameComponent. The original file name is not in the binary's strings.
// GetPreferredSize, CalculateDimensions, Paint and InitialiseStatic are still to do.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIFrameComponent.h"
#include "TGUIComponentInfo.h"
#include "TMemory.h"
#include "TGUIInterface.h"
#include "TSystem.h"

namespace Toshi {

TGUIComponentInfo TGUIFrameComponent::ms_component_info;

TGUIFrameComponent::TGUIFrameComponent(const TGUIFrameComponent& other)
    : TGUIComponent(other)
{
    CopyElements(m_aElements, other.m_aElements, ELEMENT_COUNT);
}

TGUIFrameComponent::~TGUIFrameComponent()
{
}

TGUIFrameComponent* TGUIFrameComponent::Clone() const
{
    return new TGUIFrameComponent(*this);
}

TGUIElement* TGUIFrameComponent::GetElements()
{
    return m_aElements;
}

const TGUIComponentInfo* TGUIFrameComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

// The cache was allocated with tmalloc by Paint
void TGUIFrameComponent::DestroyCache(void* cache) const
{
    tfree(cache);
}

TClass TGUIFrameComponent::m_sClass("TGUIFrameComponent", &TGUIComponent::m_sClass, TGUIFrameComponent::CreateObject,
                                    TGUIFrameComponent::CreateObjectInPlace, TGUIFrameComponent::InitialiseStatic,
                                    TGUIFrameComponent::DeinitialiseStatic, 0x10000);

TClass& TGUIFrameComponent::GetClass() const
{
    return m_sClass;
}

// The names are in the order of the elements in m_aElements
void __stdcall TGUIFrameComponent::InitialiseStatic()
{
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("topleft"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("topright"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("bottomleft"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("bottomright"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("top"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("bottom"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("left"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("right"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("middle"));
    ms_component_info.SetComponentName(TSystem::GetCStringPool()->Get("TGUIFrameComponent"));
    ms_component_info.SetComponentLabel(TSystem::GetCStringPool()->Get("3x3 Frame"));
    TGUIInterface::AddComponentClass(&ms_component_info);
}

void __stdcall TGUIFrameComponent::DeinitialiseStatic()
{
}

TObject* __stdcall TGUIFrameComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIFrameComponent;
}

TObject* __stdcall TGUIFrameComponent::CreateObject()
{
    return new TGUIFrameComponent;
}

// The frame's borders and margins, without anything inside
bool TGUIFrameComponent::GetPreferredSize(PPropertyValue* value, int& width, int& height, short maxWidth, short maxHeight) const
{
    Cache cache;
    CalculateDimensions(value, &cache);
    int frameWidth = cache.m_usLeft + cache.m_usRight;
    frameWidth += GetMarginLeft();
    frameWidth += GetMarginRight();
    width = frameWidth;
    int frameHeight = cache.m_usTop + cache.m_usBottom;
    frameHeight += GetMarginTop();
    frameHeight += GetMarginBottom();
    height = frameHeight;
    return true;
}

} // namespace Toshi
