// TGUIComponentCache: construction and the bounding box. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TGUIComponentCache.h"

namespace Toshi {

TGUIComponentCache::TGUIComponentCache()
{
}

// The box is copied; the component data stays with the other cache.
TGUIComponentCache::TGUIComponentCache(const TGUIComponentCache& other) : m_oBBox(other.m_oBBox)
{
}

TGUIComponentCache& TGUIComponentCache::operator=(const TGUIComponentCache& other)
{
    m_oBBox = other.m_oBBox;
    Invalidate();
    return *this;
}

TGUIComponentCache::~TGUIComponentCache()
{
    Invalidate();
}

const TGUIRectangle& TGUIComponentCache::GetBBox() const
{
    return m_oBBox;
}

TGUIRectangle& TGUIComponentCache::ModifyBBox(const TGUIComponent*)
{
    Invalidate();
    return m_oBBox;
}

// The component data only has to go when the size changes.
void TGUIComponentCache::SetBBox(const TGUIRectangle& box, const TGUIComponent*)
{
    if (box.GetWidth() != m_oBBox.GetWidth() || box.GetHeight() != m_oBBox.GetHeight()) {
        Invalidate();
    }
    m_oBBox = box;
}

} // namespace Toshi
