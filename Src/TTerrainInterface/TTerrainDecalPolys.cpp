// TTerrainDecal: the polygons of the decals, and the free list they go back to.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainInterface.h"

namespace Toshi {

TQList<TTerrainDecal::APoly> TTerrainDecal::m_oPolyFreeList;

void __stdcall TTerrainDecal::ClearPolyFreeList()
{
    APoly* poly = m_oPolyFreeList.RemoveHead();
    while (poly != 0)
    {
        delete poly;
        poly = m_oPolyFreeList.RemoveHead();
    }
}

void TTerrainDecal::ClearPolyList()
{
    while (!m_oPolyList.IsEmpty())
    {
        m_oPolyFreeList.InsertHead(m_oPolyList.RemoveHead());
    }
    m_uiNumPolys = 0;
}

} // namespace Toshi
