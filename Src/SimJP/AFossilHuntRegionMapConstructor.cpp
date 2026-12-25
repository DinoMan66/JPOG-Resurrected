// AFossilHuntRegionMap (SimJP.exe): the constructor.
#include "AFossilHuntRegionMap.h"

AFossilHuntRegionMap::AFossilHuntRegionMap()
    : m_pReticle(0), m_pRegions(0), m_pSelectedRegion(0), m_bFixedSelectedRegion(false), m_pOwnerDialog(0)
{
    m_pWidgetInfo = ms_widget_info;
}
