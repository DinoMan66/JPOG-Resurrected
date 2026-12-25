// Z:\Toshi\Source\TGUI - TGUIIconComponent. The original file name is not in the binary's strings.
// Paint and InitialiseStatic (which fills in ms_component_info) are still to do.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIIconComponent.h"
#include "TGUIComponentInfo.h"
#include "TSystem.h"
#include "TGUIInterface.h"

namespace Toshi {

TGUIComponentInfo TGUIIconComponent::ms_component_info;

TGUIIconComponent::TGUIIconComponent(const TGUIIconComponent& other)
    : TGUIComponent(other)
{
    CopyElements(&m_oIcon, &other.m_oIcon, 1);
}

TGUIIconComponent::~TGUIIconComponent()
{
}

TGUIIconComponent* TGUIIconComponent::Clone() const
{
    return new TGUIIconComponent(*this);
}

bool TGUIIconComponent::GetPreferredSize(PPropertyValue* value, int& width, int& height,
                                         short maxWidth, short maxHeight) const
{
    m_oIcon.GetPreferredSize(value, width, height);
    width += GetMarginWidth();
    height += GetMarginHeight();
    return true;
}

TGUIElement* TGUIIconComponent::GetElements()
{
    return &m_oIcon;
}

const TGUIComponentInfo* TGUIIconComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TClass TGUIIconComponent::m_sClass("TGUIIconComponent", &TGUIComponent::m_sClass, TGUIIconComponent::CreateObject,
                                   TGUIIconComponent::CreateObjectInPlace, TGUIIconComponent::InitialiseStatic,
                                   TGUIIconComponent::DeinitialiseStatic, 0x10000);

TClass& TGUIIconComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIIconComponent::DeinitialiseStatic()
{
}

TObject* __stdcall TGUIIconComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIIconComponent;
}

TObject* __stdcall TGUIIconComponent::CreateObject()
{
    return new TGUIIconComponent;
}

void __stdcall TGUIIconComponent::InitialiseStatic()
{
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("icon"));
    ms_component_info.SetComponentName(TSystem::GetCStringPool()->Get("TGUIIconComponent"));
    ms_component_info.SetComponentLabel(TSystem::GetCStringPool()->Get("1x1 Icon"));
    TGUIInterface::AddComponentClass(&ms_component_info);
}

} // namespace Toshi
