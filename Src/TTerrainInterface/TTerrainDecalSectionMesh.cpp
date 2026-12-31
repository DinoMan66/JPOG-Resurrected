// TTerrainDecalSectionMesh: a mesh made from the triangles of a decal (0x58B0-0x5B00).
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainDecalSectionMesh.h"

namespace Toshi {

void TTerrainDecalSectionMesh::f100058b0(int numTriangles, int zBias, TMaterial* material)
{
    TSysShader* shader = static_cast<TSysShader*>(
        TRenderInterface::GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(8)));
    unsigned short numVertices = numTriangles * 3;
    m_pMesh = shader->CreateMesh(0);
    m_pMesh->Create(TSysMesh::FLAG_STATIC_VERTICES | TSysMesh::FLAG_STATIC_INDICES, numVertices, numVertices);
    material->SetFlag(1, true);
    m_pMesh->SetMaterial(static_cast<TSysMaterial*>(material));
    m_pMesh->SetZBias(zBias);
    m_pMesh->Lock(&m_oBuffer);
    m_pIndices = m_oBuffer.m_oIndices.m_pIndices;
    m_pVertices = reinterpret_cast<DecalVertex*>(m_oBuffer.m_oVertices.m_apStreams[0]);
}

bool TTerrainDecalSectionMesh::f10005ac0()
{
    return m_pMesh->GetMaxVertices() - m_iNumVertices >= 3;
}

void TTerrainDecalSectionMesh::f10005ae0()
{
    m_pMesh->Unlock(m_iNumVertices, m_iNumIndices);
}

} // namespace Toshi
