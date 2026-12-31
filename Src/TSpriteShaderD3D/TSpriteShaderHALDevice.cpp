// TSpriteShaderHAL: the pools come back after the device was lost.
#include "TSpriteShaderD3D.h"
#include "TIndexFactoryResourceInterface.h"
#include "TIndexPoolResourceInterface.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TVertexFactoryResourceInterface.h"
#include "TVertexPoolResourceInterface.h"

namespace Toshi {

bool TSpriteShaderHAL::OnResetDevice()
{
    unsigned int vertexFlags = 0;
    TVertexFactoryResourceInterface* vertexFactory = static_cast<TVertexFactoryResourceInterface*>(m_pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(1)));
    if (m_uiMeshFlags & 1)
    {
        vertexFlags = 1;
    }
    else if (m_uiMeshFlags & 2)
    {
        vertexFlags = 2;
    }
    else if (m_uiMeshFlags & 4)
    {
        vertexFlags = 4;
    }
    m_pVertexPool = vertexFactory->CreatePool(m_usMaxVertices, vertexFlags);

    unsigned int indexFlags = 0;
    TIndexFactoryResourceInterface* indexFactory = static_cast<TIndexFactoryResourceInterface*>(m_pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(6)));
    unsigned int primitiveFlags = (m_uiMeshFlags & 0x40) ? 8 : 0x10;
    if (m_uiMeshFlags & 8)
    {
        indexFlags = 1;
    }
    else if (m_uiMeshFlags & 0x10)
    {
        indexFlags = 2;
    }
    else if (m_uiMeshFlags & 0x20)
    {
        indexFlags = 4;
    }
    m_pIndexPool = indexFactory->CreatePool(m_usMaxIndices, indexFlags | primitiveFlags);

    for (TNodeList<MeshNode>::Iterator it = m_oMeshes.Begin(); it != m_oMeshes.End(); ++it)
    {
        TSpriteMesh* mesh = it->m_pMesh;
        mesh->f10001f20(m_pVertexPool);
        mesh->f10001f10(m_pIndexPool);
    }
    Validate();
    return true;
}

// In its own TU: Flush calls it out of line, and ICC inlines it into Flush when both are in one TU, even defined after it.
unsigned long TSpriteShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

} // namespace Toshi
