// TTerrainDecal: adding a polygon.
#define TTERRAININTERFACE_EXPORTS
#define TQLIST_FORM 2       // IsEmpty gives an int here
#include "TNewDelete.h"
#include "TTerrainInterface.h"

namespace Toshi {

// The polygon comes from the free list when that has one left
void TTerrainDecal::AddTriangeToPolyList(TVector2& pos1, TVector2& pos2, TVector2& pos3, TVector2& uv1, TVector2& uv2, TVector2& uv3,
                                         unsigned int colour1, unsigned int colour2, unsigned int colour3)
{
    APoly* poly;
    if (m_oPolyFreeList.IsEmpty())
    {
        poly = new APoly;
    }
    else
    {
        poly = m_oPolyFreeList.RemoveHead();
    }
    poly->m_oPos1 = pos1;
    poly->m_oPos2 = pos2;
    poly->m_oPos3 = pos3;
    poly->m_oUV1 = uv1;
    poly->m_oUV2 = uv2;
    poly->m_oUV3 = uv3;
    poly->m_uiColour1 = colour1;
    poly->m_uiColour2 = colour2;
    poly->m_uiColour3 = colour3;
    m_oPolyList.InsertHead(poly);
    m_uiNumPolys++;
    Invalidate();
}

} // namespace Toshi
