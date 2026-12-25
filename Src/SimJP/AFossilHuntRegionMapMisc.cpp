// AFossilHuntRegionMap: a map of a fixed size that follows the pointer.
#include "AFossilHuntRegionMap.h"
#include "AFossilHuntRegion.h"

bool AFossilHuntRegionMap::OnPointerExit()
{
    if (!m_bFixedSelectedRegion)
    {
        SetSelectedRegion(0);
    }
    return Toshi::TGUIWidget::OnPointerExit();
}

bool AFossilHuntRegionMap::OnPointerEnter()
{
    m_bFixedSelectedRegion = false;
    return Toshi::TGUIWidget::OnPointerEnter();
}

bool AFossilHuntRegionMap::OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int button)
{
    if (Toshi::TGUIWidget::OnButtonRelease(event, button) == true || (button & 0x4001))
    {
        return true;
    }
    return false;
}

void AFossilHuntRegionMap::Layout(short, short)
{
    SetSize(0x100, 0x100);
}

AFossilHuntRegionMap* AFossilHuntRegionMap::Clone() const
{
    return new AFossilHuntRegionMap(*this);
}

void AFossilHuntRegionMap::SetRegionList(Toshi::TNodeList<AFossilHuntRegion>& regions)
{
    m_pRegions = &regions;
    if (regions.Begin() == regions.End())
    {
        SetSelectedRegion(0);
        return;
    }
    SetSelectedRegion(regions.Begin());
}

bool AFossilHuntRegionMap::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int button)
{
    if (Toshi::TGUIWidget::OnButtonPress(event, button) == true || (button & 0x4001))
    {
        return true;
    }
    if (button & 0x400)
    {
        MoveRecticle(Toshi::TVector2(1.0f, 0.0f));
        return true;
    }
    if (button & 0x1000)
    {
        MoveRecticle(Toshi::TVector2(-1.0f, 0.0f));
        return true;
    }
    if (button & 0x200)
    {
        MoveRecticle(Toshi::TVector2(0.0f, -1.0f));
        return true;
    }
    if (button & 0x800)
    {
        MoveRecticle(Toshi::TVector2(0.0f, 1.0f));
        return true;
    }
    return false;
}
