// TTerrainDecal: the polygons of the decals, and the free list they go back to.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainInterface.h"
#include "TTerrainDecalSectionMesh.h"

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

// The polygons go back to the free list
void TTerrainDecal::RemoveTrisWithMatchingPos2(TVector2& pos)
{
    TQList<APoly>::Iterator it = m_oPolyList.Begin();
    while (it != m_oPolyList.End())
    {
        APoly* poly = it;
        ++it;
        if (poly->m_oPos2.IsEqual(pos))
        {
            poly->Remove();
            m_oPolyFreeList.InsertHead(poly);
            m_uiNumPolys--;
        }
    }
    Invalidate();
}

TTerrainDecalSection::~TTerrainDecalSection()
{
    if (IsLinked() == true)
        Remove();
    Invalidate();
}

void TTerrainDecal::SetMaterial(TMaterial* material)
{
    m_pMaterial = material;
    Invalidate();
}

} // namespace Toshi
