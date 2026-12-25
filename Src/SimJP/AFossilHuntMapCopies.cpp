// The copy constructor of the fossil hunt maps' base class (the maps call it out of line).
#include "AFossilHuntRegionMap.h"

AFossilHuntRegionMap::AFossilHuntRegionMap(const AFossilHuntRegionMap& other)
    : Toshi::TGUIWidget(other),
      m_bFixedSelectedRegion(false)
{
    m_pWidgetInfo = ms_widget_info;
}
