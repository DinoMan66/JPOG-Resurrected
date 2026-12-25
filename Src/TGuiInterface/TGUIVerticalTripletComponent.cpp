// Z:\Toshi\Source\TGUI - TGUIVerticalTripletComponent. The original file name is not in the binary's strings.
// CalculateDimensions, Paint and InitialiseStatic (which fills in ms_component_info) are still to do.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIVerticalTripletComponent.h"
#include "TGUIComponentInfo.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIRectangle.h"

namespace Toshi {

TGUIComponentInfo TGUIVerticalTripletComponent::ms_component_info;

TGUIVerticalTripletComponent::TGUIVerticalTripletComponent(const TGUIVerticalTripletComponent& other)
    : TGUIComponent(other)
{
    CopyElements(m_aElements, other.m_aElements, ELEMENT_COUNT);
}

TGUIVerticalTripletComponent::~TGUIVerticalTripletComponent()
{
}

TGUIVerticalTripletComponent* TGUIVerticalTripletComponent::Clone() const
{
    return new TGUIVerticalTripletComponent(*this);
}

bool TGUIVerticalTripletComponent::GetPreferredSize(PPropertyValue* value, int& width, int& height,
                                                    short maxWidth, short maxHeight) const
{
    int contentWidth = 0;
    int topHeight = 0;
    int middleHeight = 0;
    int bottomHeight = 0;
    CalculateDimensions(value, contentWidth, topHeight, middleHeight, bottomHeight);
    width = contentWidth;
    height = topHeight + middleHeight + bottomHeight;
    return true;
}

TGUIElement* TGUIVerticalTripletComponent::GetElements()
{
    return m_aElements;
}

const TGUIComponentInfo* TGUIVerticalTripletComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TClass TGUIVerticalTripletComponent::m_sClass("TGUIVerticalTripletComponent", &TGUIComponent::m_sClass,
                                                TGUIVerticalTripletComponent::CreateObject,
                                                TGUIVerticalTripletComponent::CreateObjectInPlace,
                                                TGUIVerticalTripletComponent::InitialiseStatic,
                                                TGUIVerticalTripletComponent::DeinitialiseStatic, 0x10000);

TClass& TGUIVerticalTripletComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIVerticalTripletComponent::DeinitialiseStatic()
{
}

TObject* __stdcall TGUIVerticalTripletComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIVerticalTripletComponent;
}

TObject* __stdcall TGUIVerticalTripletComponent::CreateObject()
{
    return new TGUIVerticalTripletComponent;
}

void __stdcall TGUIVerticalTripletComponent::InitialiseStatic()
{
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("top"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("middle"));
    ms_component_info.AddElementName(TSystem::GetCStringPool()->Get("bottom"));
    ms_component_info.SetComponentName(TSystem::GetCStringPool()->Get("TGUIVerticalTripletComponent"));
    ms_component_info.SetComponentLabel(TSystem::GetCStringPool()->Get("3x1 Vertical Stretch"));
    TGUIInterface::AddComponentClass(&ms_component_info);
}

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

void TGUIVerticalTripletComponent::CalculateDimensions(PPropertyValue* value, int& width, int& topHeight, int& middleHeight, int& bottomHeight) const
{
    int sizes[ELEMENT_COUNT][2];
    for (int i = 0; i < ELEMENT_COUNT; i++) {
        m_aElements[i].GetPreferredSize(value, sizes[i][0], sizes[i][1]);
    }
    width = Max(sizes[0][0], Max(sizes[2][0], sizes[1][0]));
    topHeight = sizes[0][1];
    middleHeight = sizes[1][1];
    bottomHeight = sizes[2][1];
}

// The middle element gets the height that the other two leave
void TGUIVerticalTripletComponent::Paint(TGUIDisplayContext* context, PPropertyValue* value, const TGUIRectangle& rect, TGUIComponentCache* cache) const
{
    int width = 0;
    int topHeight = 0;
    int middleHeight = 0;
    int bottomHeight = 0;
    CalculateDimensions(value, width, topHeight, middleHeight, bottomHeight);
    int middleY = rect.m_iY + topHeight;
    int bottomY = rect.m_iY + rect.m_iHeight - bottomHeight;
    middleHeight = rect.m_iHeight - (topHeight + bottomHeight);
    width = rect.m_iWidth;
    TGUIRectangle box(rect.m_iX, rect.m_iY, width, topHeight);
    m_aElements[0].Paint(context, value, &box);
    box.m_iX = rect.m_iX;
    box.m_iY = middleY;
    box.m_iWidth = width;
    box.m_iHeight = middleHeight;
    m_aElements[1].Paint(context, value, &box);
    box.m_iX = rect.m_iX;
    box.m_iY = bottomY;
    box.m_iWidth = width;
    box.m_iHeight = bottomHeight;
    m_aElements[2].Paint(context, value, &box);
}

} // namespace Toshi
