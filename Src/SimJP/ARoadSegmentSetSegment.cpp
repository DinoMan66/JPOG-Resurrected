// ARoadSegment: the segment gets other ends.
#include "ARoadSegment.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

void ARoadSegment::SetSegment(ARoadPoint* start, ARoadPoint* end)
{
    AParkManager::GetTerrain()->DestroyDecal(m_pDecal);
    m_apEnds[0] = start;
    m_apEnds[1] = end;
    m_pDecal = 0;
}
