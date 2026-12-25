// AFossilHuntGroundMap: the copy constructor (Clone calls it out of line).
#include "AFossilHuntGroundMap.h"

AFossilHuntGroundMap::AFossilHuntGroundMap(const AFossilHuntGroundMap& other)
    : AFossilHuntRegionMap(other)
{
    m_pWidgetInfo = ms_widget_info;
}
