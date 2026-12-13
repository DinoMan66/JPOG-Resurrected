// AFossilHuntGroundMap: the map the player picks a fossil hunting ground on.
#include "AFossilHuntGroundMap.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntGroundMap)

void AFossilHuntGroundMap::SetHuntGround(AFossilHuntGround* huntGround)
{
    m_pHuntGround = huntGround;
}

int AFossilHuntGroundMap::GetYOffset() const
{
    return 0;
}

int AFossilHuntGroundMap::GetXOffset() const
{
    return 0x100;
}

const Toshi::TGUIWidgetInfo* __stdcall AFossilHuntGroundMap::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* AFossilHuntGroundMap::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AFossilHuntGroundMap::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}
