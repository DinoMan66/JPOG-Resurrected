// Z:\Toshi\Source\TGUI - TGUIFrameComponent. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TOSHI_MATH_CLIP_INT
#define TGUICOMPONENT_FUNCTIONS_INLINED
#include "TNewDelete.h"
#include "TGUIFrameComponent.h"
#include "TGUIComponentInfo.h"
#include "TMemory.h"
#include "TGUIInterface.h"
#include "TSystem.h"
#include "TGUIColour.h"
#include "TGUIComponentCache.h"
#include "TGUIDisplayContext.h"
#include "TGUIRectangle.h"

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

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

// The size of each border is that of its largest element.  The width and height of the inside look only at the widths.
void TGUIFrameComponent::CalculateDimensions(PPropertyValue* value, Cache* cache) const
{
    int sizes[ELEMENT_COUNT][2];
    for (int i = 0; i < ELEMENT_COUNT; i++) {
        m_aElements[i].GetPreferredSize(value, sizes[i][0], sizes[i][1]);
    }
    cache->m_usTop = Max(sizes[0][1], Max(sizes[1][1], sizes[4][1]));
    cache->m_usBottom = Max(sizes[2][1], Max(sizes[3][1], sizes[5][1]));
    cache->m_usLeft = Max(sizes[0][0], Max(sizes[2][0], sizes[6][0]));
    cache->m_usRight = Max(sizes[1][0], Max(sizes[3][0], sizes[7][0]));
    cache->m_usMiddleWidth = Max(sizes[4][0], Max(sizes[5][0], sizes[8][0])) - GetMarginLeft() - GetMarginRight();
    cache->m_usMiddleHeight = Max(sizes[6][0], Max(sizes[7][0], sizes[8][0])) - GetMarginTop() - GetMarginBottom();
}

// The cache keeps the sizes of the borders and of the inside, so that they are calculated once.
void TGUIFrameComponent::Paint(TGUIDisplayContext* context, PPropertyValue* value, const TGUIRectangle& rect, TGUIComponentCache* cache) const
{
    Cache* sizes = static_cast<Cache*>(cache->GetData(this));
    if (sizes == 0) {
        sizes = new Cache;
        CalculateDimensions(value, sizes);
        cache->SetData(this, sizes);
        sizes->m_usMiddleWidth = Max(0, rect.m_iWidth - GetMarginWidth() - sizes->m_usLeft - sizes->m_usRight);
        sizes->m_usMiddleHeight = Max(0, rect.m_iHeight - GetMarginHeight() - sizes->m_usTop - sizes->m_usBottom);
    }
    int left = rect.m_iX + GetMarginLeft();
    int rightX = rect.m_iX - GetMarginRight() + rect.m_iWidth - sizes->m_usRight;
    int top = rect.m_iY + GetMarginTop();
    int bottomY = rect.m_iY - GetMarginBottom() + rect.m_iHeight - sizes->m_usBottom;
    int middleX = left + sizes->m_usLeft;
    int middleY = top + sizes->m_usTop;
    TGUIRectangle box;
    if (m_apFunctions[0] != 0 || m_apFunctions[1] != 0) {
        TGUIRectangle size;
        TGUIColour colour;
        if (m_apFunctions[0] != 0) {
            colour.SetAlpha((unsigned char)ComputeAlphaFunction(context->GetCurrentTime()));
        }
        if (m_apFunctions[1] != 0) {
            ComputeSizeFunction(context->GetCurrentTime(), size);
        }
        box.m_iX = left;
        box.m_iY = top;
        box.m_iWidth = sizes->m_usLeft;
        box.m_iHeight = sizes->m_usTop;
        m_aElements[0].Paint(context, value, &box, &size, colour);
        box.m_iX = middleX;
        box.m_iY = top;
        box.m_iWidth = sizes->m_usMiddleWidth;
        box.m_iHeight = sizes->m_usTop;
        m_aElements[4].Paint(context, value, &box, &size, colour);
        box.m_iX = rightX;
        box.m_iY = top;
        box.m_iWidth = sizes->m_usRight;
        box.m_iHeight = sizes->m_usTop;
        m_aElements[1].Paint(context, value, &box, &size, colour);
        box.m_iX = left;
        box.m_iY = middleY;
        box.m_iWidth = sizes->m_usLeft;
        box.m_iHeight = sizes->m_usMiddleHeight;
        m_aElements[6].Paint(context, value, &box, &size, colour);
        box.m_iX = middleX;
        box.m_iY = middleY;
        box.m_iWidth = sizes->m_usMiddleWidth;
        box.m_iHeight = sizes->m_usMiddleHeight;
        m_aElements[8].Paint(context, value, &box, &size, colour);
        box.m_iX = rightX;
        box.m_iY = middleY;
        box.m_iWidth = sizes->m_usRight;
        box.m_iHeight = sizes->m_usMiddleHeight;
        m_aElements[7].Paint(context, value, &box, &size, colour);
        box.m_iX = left;
        box.m_iY = bottomY;
        box.m_iWidth = sizes->m_usLeft;
        box.m_iHeight = sizes->m_usBottom;
        m_aElements[2].Paint(context, value, &box, &size, colour);
        box.m_iX = middleX;
        box.m_iY = bottomY;
        box.m_iWidth = sizes->m_usMiddleWidth;
        box.m_iHeight = sizes->m_usBottom;
        m_aElements[5].Paint(context, value, &box, &size, colour);
        box.m_iX = rightX;
        box.m_iY = bottomY;
        box.m_iWidth = sizes->m_usRight;
        box.m_iHeight = sizes->m_usBottom;
        m_aElements[3].Paint(context, value, &box, &size, colour);
    } else {
        box.m_iX = left;
        box.m_iY = top;
        box.m_iWidth = sizes->m_usLeft;
        box.m_iHeight = sizes->m_usTop;
        m_aElements[0].Paint(context, value, &box);
        box.m_iX = middleX;
        box.m_iY = top;
        box.m_iWidth = sizes->m_usMiddleWidth;
        box.m_iHeight = sizes->m_usTop;
        m_aElements[4].Paint(context, value, &box);
        box.m_iX = rightX;
        box.m_iY = top;
        box.m_iWidth = sizes->m_usRight;
        box.m_iHeight = sizes->m_usTop;
        m_aElements[1].Paint(context, value, &box);
        box.m_iX = left;
        box.m_iY = middleY;
        box.m_iWidth = sizes->m_usLeft;
        box.m_iHeight = sizes->m_usMiddleHeight;
        m_aElements[6].Paint(context, value, &box);
        box.m_iX = middleX;
        box.m_iY = middleY;
        box.m_iWidth = sizes->m_usMiddleWidth;
        box.m_iHeight = sizes->m_usMiddleHeight;
        m_aElements[8].Paint(context, value, &box);
        box.m_iX = rightX;
        box.m_iY = middleY;
        box.m_iWidth = sizes->m_usRight;
        box.m_iHeight = sizes->m_usMiddleHeight;
        m_aElements[7].Paint(context, value, &box);
        box.m_iX = left;
        box.m_iY = bottomY;
        box.m_iWidth = sizes->m_usLeft;
        box.m_iHeight = sizes->m_usBottom;
        m_aElements[2].Paint(context, value, &box);
        box.m_iX = middleX;
        box.m_iY = bottomY;
        box.m_iWidth = sizes->m_usMiddleWidth;
        box.m_iHeight = sizes->m_usBottom;
        m_aElements[5].Paint(context, value, &box);
        box.m_iX = rightX;
        box.m_iY = bottomY;
        box.m_iWidth = sizes->m_usRight;
        box.m_iHeight = sizes->m_usBottom;
        m_aElements[3].Paint(context, value, &box);
    }
}

} // namespace Toshi
