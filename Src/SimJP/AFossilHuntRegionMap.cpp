// AFossilHuntRegionMap: the map of fossil hunting regions.
#include "AFossilHuntRegionMap.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntRegionMap)

int AFossilHuntRegionMap::GetYOffset() const
{
    return 0;
}

int AFossilHuntRegionMap::GetXOffset() const
{
    return 0;
}

AFossilHuntRegion* AFossilHuntRegionMap::GetSelectedRegion() const
{
    return m_pSelectedRegion;
}

void AFossilHuntRegionMap::SetOwnerDialog(AFossilHuntDialog* dialog)
{
    m_pOwnerDialog = dialog;
}

bool AFossilHuntRegionMap::AcceptsFocus() const
{
    return true;
}

void AFossilHuntRegionMap::SetFixedSelectedRegion(bool fixedRegion)
{
    m_bFixedSelectedRegion = fixedRegion;
}

void AFossilHuntRegionMap::Pack()
{
    m_bPacked = true;
}

const Toshi::TGUIWidgetInfo* __stdcall AFossilHuntRegionMap::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* AFossilHuntRegionMap::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AFossilHuntRegionMap::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}
