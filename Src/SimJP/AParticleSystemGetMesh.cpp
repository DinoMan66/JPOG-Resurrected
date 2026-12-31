// AParticleSystem::GetMesh (apart from the functions of ALockedMesh, which the original calls: TU-split rule).
#include "AParticleSystem.h"
#include "TSysShader.h"

// Finds room for numVertices more vertices of a material. A mesh that is too full is drawn first; a new one has at
// least minVertices vertices, or it is the last free one.
AParticleSystem::ALockedMesh* AParticleSystem::GetMesh(unsigned int minVertices, unsigned int numVertices, MATERIAL material)
{
    ALockedMesh* mesh = &m_aoBatches[material];
    if (mesh->IsUsed() == true)
    {
        if (mesh->m_pMesh->GetMaxVertices() - mesh->m_uiNumVertices >= numVertices)
        {
            return mesh;
        }
        mesh->Render();
    }
    if (!mesh->IsUsed() && m_oFreeMeshes.Count() > 0)
    {
        for (Toshi::TNodeList<AMeshNode>::Iterator it = m_oFreeMeshes.Begin(); it != m_oFreeMeshes.End(); ++it)
        {
            if (it->m_pMesh->GetMaxVertices() >= minVertices)
            {
                AMeshNode* node = m_oFreeMeshes.Remove(it.Get());
                m_oLockedMeshes.InsertTail(node);
                mesh->Lock(node->m_pMesh, m_apSysMaterials[material]);
                return mesh;
            }
        }
        AMeshNode* last = m_oFreeMeshes.RemoveTail();
        m_oLockedMeshes.InsertTail(last);
        mesh->Lock(last->m_pMesh, m_apSysMaterials[material]);
        return mesh;
    }
    return 0;
}
