// Toshi::TModelD3D - creation, loading and deletion.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TModelD3D.h"
#include "TAnimation.h"
#include "TShader.h"

namespace Toshi {

bool TModelD3D::Create(const char* name, bool load)
{
    m_uiFlags |= FLAG_CREATED;
    if (load == true)
    {
        if (!Load(name))
        {
            m_uiFlags &= ~FLAG_CREATED;
            return false;
        }
    }
    return true;
}

void TModelD3D::Delete()
{
    Unload();
    delete this;
}

bool TModelD3D::Load(const char* name)
{
    if (IsLoaded() == true)
        return true;
    if (!LoadTMD(name))
        return false;
    m_uiFlags |= FLAG_LOADED;
    return true;
}

TModelD3D::~TModelD3D()
{
}

void TModelD3D::Unload()
{
    if (m_pSkeleton != 0)
    {
        m_pSkeleton->Delete();
        m_pSkeleton = 0;
    }
    for (int lod = 0; lod < m_iLODCount; lod++)
    {
        if (m_aLODs[lod].m_ppMeshes != 0)
        {
            for (int mesh = 0; mesh < m_aLODs[lod].m_iMeshCount; mesh++)
            {
                if (m_aLODs[lod].m_ppMeshes[mesh] != 0)
                {
                    m_aLODs[lod].m_ppMeshes[mesh]->DestroyResource();
                    m_aLODs[lod].m_ppMeshes[mesh] = 0;
                }
            }
            delete[] m_aLODs[lod].m_ppMeshes;
            m_aLODs[lod].m_ppMeshes = 0;
            m_aLODs[lod].m_iMeshCount = 0;
        }
    }
    m_uiFlags &= ~FLAG_LOADED;
}

} // namespace Toshi
