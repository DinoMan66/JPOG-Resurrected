// AParticleSystem::GetMesh, and the meshes that the particles are written into.
#include "AParticleSystem.h"
#include "TSysShader.h"

void AParticleSystem::ALockedMesh::Lock(Toshi::TSysMesh* mesh, Toshi::TSysMaterial* material)
{
    m_pMesh = mesh;
    m_pMesh->Lock(&m_oBuffer);
    m_uiNumVertices = 0;
    m_uiNumIndices = 0;
    m_pIndices = m_oBuffer.m_oIndices.m_pIndices;
    m_pVertices = m_oBuffer.m_oVertices.m_apStreams[0];
    m_pMesh->SetMaterial(material);
}

void AParticleSystem::ALockedMesh::Render()
{
    if (m_pMesh)
    {
        m_pMesh->Unlock(static_cast<unsigned short>(m_uiNumVertices), static_cast<unsigned short>(m_uiNumIndices));
        m_pMesh->Render();
        m_pMesh = 0;
        m_uiNumVertices = 0;
        m_uiNumIndices = 0;
        m_pIndices = 0;
        m_pVertices = 0;
    }
}
