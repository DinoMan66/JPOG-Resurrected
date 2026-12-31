// Z:\Toshi\Source\TGUI - TGUIHorizontalTripletComponent. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TOSHI_MATH_CLIP_INT
#define TGUICOMPONENT_FUNCTIONS_INLINED
#include "TNewDelete.h"
#include "TGUIHorizontalTripletComponent.h"
#include "TGUIComponentInfo.h"
#include "TSystem.h"
#include "TGUIColour.h"
#include "TGUIComponentCache.h"
#include "TGUIDisplayContext.h"
#include "TGUIRectangle.h"
#include "TGUIInterface.h"

namespace Toshi {

TGUIComponentInfo TGUIHorizontalTripletComponent::ms_component_info;

TGUIHorizontalTripletComponent::TGUIHorizontalTripletComponent(const TGUIHorizontalTripletComponent& other)
    : TGUIComponent(other)
{
    CopyElements(m_aElements, other.m_aElements, ELEMENT_COUNT);
}

TGUIHorizontalTripletComponent::~TGUIHorizontalTripletComponent()
{
}

TGUIHorizontalTripletComponent* TGUIHorizontalTripletComponent::Clone() const
{
    return new TGUIHorizontalTripletComponent(*this);
}

bool TGUIHorizontalTripletComponent::GetPreferredSize(PPropertyValue* value, int& width, int& height,
                                                      short maxWidth, short maxHeight) const
{
    int contentHeight = 0;
    int leftWidth = 0;
    int middleWidth = 0;
    int rightWidth = 0;
    CalculateDimensions(value, contentHeight, leftWidth, middleWidth, rightWidth);
    width = leftWidth + middleWidth + rightWidth + GetMarginLeft() + GetMarginRight();
    height = contentHeight + GetMarginTop() + GetMarginBottom();
    return true;
}

TGUIElement* TGUIHorizontalTripletComponent::GetElements()
{
    return m_aElements;
}

const TGUIComponentInfo* TGUIHorizontalTripletComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TClass TGUIHorizontalTripletComponent::m_sClass("TGUIHorizontalTripletComponent", &TGUIComponent::m_sClass,
                                                TGUIHorizontalTripletComponent::CreateObject,
                                                TGUIHorizontalTripletComponent::CreateObjectInPlace,
                                                TGUIHorizontalTripletComponent::InitialiseStatic,
                                                TGUIHorizontalTripletComponent::DeinitialiseStatic, 0x10000);

TClass& TGUIHorizontalTripletComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIHorizontalTripletComponent::DeinitialiseStatic()
{
}

TObject* __stdcall TGUIHorizontalTripletComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIHorizontalTripletComponent;
}

TObject* __stdcall TGUIHorizontalTripletComponent::CreateObject()
{
    return new TGUIHorizontalTripletComponent;
}

void __stdcall TGUIHorizontalTripletComponent::InitialiseStatic()
{
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("left"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("middle"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("right"));
    ms_component_info.SetComponentName(TSystem::GetCStringPool()->Get("TGUIHorizontalTripletComponent"));
    ms_component_info.SetComponentLabel(TSystem::GetCStringPool()->Get("1x3 Horizontal Stretch"));
    TGUIInterface::AddComponentClass(&ms_component_info);
}

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

void TGUIHorizontalTripletComponent::CalculateDimensions(PPropertyValue* value, int& height, int& leftWidth, int& middleWidth, int& rightWidth) const
{
    int sizes[ELEMENT_COUNT][2];
    for (int i = 0; i < ELEMENT_COUNT; i++) {
        m_aElements[i].GetPreferredSize(value, sizes[i][0], sizes[i][1]);
    }
    height = Max(sizes[0][1], Max(sizes[2][1], sizes[1][1]));
    leftWidth = sizes[0][0];
    middleWidth = sizes[1][0];
    rightWidth = sizes[2][0];
}

// The middle element gets the width that the other two leave. When they do not fit they share the width in proportion
void TGUIHorizontalTripletComponent::Paint(TGUIDisplayContext* context, PPropertyValue* value, const TGUIRectangle& rect, TGUIComponentCache* cache) const
{
    int height = 0;
    int leftWidth = 0;
    int middleWidth = 0;
    int rightWidth = 0;
    CalculateDimensions(value, height, leftWidth, middleWidth, rightWidth);
    int available = rect.m_iWidth - GetMarginWidth();
    if (leftWidth + rightWidth > available) {
        leftWidth = (int)((float)available / (leftWidth + rightWidth) * leftWidth);
        rightWidth = available - leftWidth;
    }
    int leftX = rect.m_iX + GetMarginLeft();
    int middleX = leftX + leftWidth;
    int rightX = rect.m_iX + rect.m_iWidth - (rightWidth + GetMarginRight());
    int y = rect.m_iY + GetMarginTop();
    middleWidth = rect.m_iWidth - (leftWidth + rightWidth) - GetMarginLeft() - GetMarginRight();
    height = rect.m_iHeight - GetMarginHeight();
    if (m_apFunctions[0] != 0 || m_apFunctions[1] != 0) {
        TGUIRectangle size;
        TGUIColour colour;
        if (m_apFunctions[0] != 0) {
            colour.SetAlpha((unsigned char)ComputeAlphaFunction(context->GetCurrentTime()));
        }
        if (m_apFunctions[1] != 0) {
            ComputeSizeFunction(context->GetCurrentTime(), size);
        }
        leftX -= size.m_iWidth;
        rightX += size.m_iWidth;
        if (leftWidth >= 0) {
            TGUIRectangle box(leftX, y, leftWidth, height);
            m_aElements[0].Paint(context, value, &box, &size, colour);
        }
        if (middleWidth >= 0) {
            TGUIRectangle box(middleX, y, middleWidth, height);
            m_aElements[1].Paint(context, value, &box, &size, colour);
        }
        if (rightWidth >= 0) {
            TGUIRectangle box(rightX, y, rightWidth, height);
            m_aElements[2].Paint(context, value, &box, &size, colour);
        }
    } else {
        if (leftWidth > 0) {
            TGUIRectangle box(leftX, y, leftWidth, height);
            m_aElements[0].Paint(context, value, &box);
        }
        if (middleWidth > 0) {
            TGUIRectangle box(middleX, y, middleWidth, height);
            m_aElements[1].Paint(context, value, &box);
        }
        if (rightWidth > 0) {
            TGUIRectangle box(rightX, y, rightWidth, height);
            m_aElements[2].Paint(context, value, &box);
        }
    }
}

} // namespace Toshi
