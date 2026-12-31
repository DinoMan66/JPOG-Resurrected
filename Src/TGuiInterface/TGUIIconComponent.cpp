// Z:\Toshi\Source\TGUI - TGUIIconComponent. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TOSHI_MATH_CLIP_INT
#define TGUICOMPONENT_FUNCTIONS_INLINED
#include "TNewDelete.h"
#include "TGUIIconComponent.h"
#include "TGUIComponentInfo.h"
#include "TSystem.h"
#include "TGUIColour.h"
#include "TGUIComponentCache.h"
#include "TGUIDisplayContext.h"
#include "TGUIRectangle.h"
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

// The icon fills the rectangle inside the margins; the functions of the component change its alpha and size over time
void TGUIIconComponent::Paint(TGUIDisplayContext* context, PPropertyValue* value, const TGUIRectangle& rect, TGUIComponentCache* cache) const
{
    if (rect.m_iWidth > 0 && rect.m_iHeight > 0) {
        TGUIRectangle area(rect.m_iX + GetMarginLeft(), rect.m_iY + GetMarginTop(), rect.m_iWidth - GetMarginWidth(),
                           rect.m_iHeight - GetMarginHeight());
        if (m_apFunctions[0] != 0 || m_apFunctions[1] != 0) {
            TGUIRectangle size;
            TGUIColour colour;
            if (m_apFunctions[0] != 0) {
                colour.SetAlpha((unsigned char)ComputeAlphaFunction(context->GetCurrentTime()));
            }
            if (m_apFunctions[1] != 0) {
                ComputeSizeFunction(context->GetCurrentTime(), size);
            }
            m_oIcon.Paint(context, value, &area, &size, colour);
        } else {
            m_oIcon.Paint(context, value, &area);
        }
    }
}

} // namespace Toshi
