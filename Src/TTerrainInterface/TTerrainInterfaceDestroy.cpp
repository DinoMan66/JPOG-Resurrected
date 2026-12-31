// TTerrainInterface: gives back everything Create made (Destroy, and the destructor that calls it out of line).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TShader.h"
#include "TTerrainMesh.h"
#include "TTerrainShader.h"
#include "TNewDelete.h"

namespace Toshi {

// Frees every element of a list and leaves the list empty.
// name: guess (inlined five times in Destroy)
template <class T>
static inline void DeleteAll(TQList<T>& list)
{
    T* element = list.RemoveHead();
    while (element)
    {
        delete element;
        element = list.RemoveHead();
    }
}

// Unlinks every element of a list.  name: guess (inlined twice in Destroy)
template <class T>
static inline void RemoveAll(TQList<T>& list)
{
    while (!list.IsEmpty())
    {
        list.RemoveHead();
    }
}

void TTerrainInterface::Destroy()
{
    m_oBeginSceneListener.Disconnect();
    ResetSections();
    for (unsigned int i = 0; i < s_ui32DefaultMeshBufferCacheSize; i++)
    {
        if (m_pMeshCache[i].m_pMesh)
        {
            m_pMeshCache[i].m_pMesh->DestroyResource();
            m_pMeshCache[i].m_pMesh = 0;
        }
    }
    for (unsigned int j = 0; j < s_ui32DefaultGrassMeshCacheSize; j++)
    {
        if (m_pGrassMeshCache[j].m_pMesh)
        {
            m_pGrassMeshCache[j].m_pMesh->DestroyResource();
            m_pGrassMeshCache[j].m_pMesh = 0;
        }
    }
    DeleteAll(m_oFreeStrataBuffers);
    DeleteAll(m_oUsedStrataBuffers);
    DeleteAll(m_oFreeShadowBuffers);
    DeleteAll(m_oUsedShadowBuffers);
    DeleteAll(m_oFreeSetElems);
    RemoveAll(m_oFreeSetElems);
    m_iNumUsedStrata = 0;
    m_iNumUsedShadow = 0;
    RemoveAll(m_oFreeMeshes);
    m_unkA0.RemoveAll();
    m_unkA8.RemoveAll();
    m_unkB0.RemoveAll();
    m_oFreeGrassMeshes.RemoveAll();
    for (int k = 0; k < 7; k++)
    {
        m_apMaterials[k]->DestroyResource();
        m_apMaterials[k] = 0;
    }
    if (m_pGrassShader)
    {
        m_pGrassShader->DestroyResource();
    }
    delete[] m_pSections;
    delete m_pSectionTree;
    delete m_pHeightField;
    m_pSections = 0;
    m_pHeightField = 0;
    m_pSectionTree = 0;
    m_pTerrainShader->m_pTerrain = 0;
    TTerrainDecalMesh::Destroy();
}

} // namespace Toshi
