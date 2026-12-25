// AParticleSystem: the animated models that particles are drawn with.
#include "AParticleSystem.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"

AAnimatableObject* AParticleSystem::GetAnimatableMesh(MESH mesh)
{
    if (m_aoFreeMeshes[mesh].Count() > 0)
    {
        AAnimatableObjectNode* node = m_aoFreeMeshes[mesh].RemoveHead();
        m_oUsedMeshes.InsertTail(node);
        node->m_pObject->SetVisible(true);
        node->m_pObject->SetRender(true, true);
        return node->m_pObject;
    }
    return 0;
}

AParticleSystem::AAnimatableObjectNode* AParticleSystem::GetExclusiveAnimatableMesh(MESH mesh)
{
    if (m_aoFreeMeshes[mesh].Count() > 0)
    {
        AAnimatableObjectNode* node = m_aoFreeMeshes[mesh].RemoveHead();
        node->m_pObject->SetVisible(true);
        node->m_pObject->SetRender(true, true);
        return node;
    }
    return 0;
}

void AParticleSystem::FreeExclusiveAnimatableMesh(AAnimatableObjectNode* node)
{
    node->m_pObject->SetVisible(false);
    node->m_pObject->SetRender(false, true);
    node->m_pObject->StopAllUserAnimationsInstant(false);
    m_aoFreeMeshes[node->m_eMesh].InsertHead(node);
}

void AParticleSystem::FreeExclusiveAnimatableMeshList(Toshi::TNodeList<AAnimatableObjectNode>& nodes)
{
    while (nodes.Count() > 0)
    {
        AAnimatableObjectNode* node = nodes.IsEmpty() ? 0 : nodes.Remove(nodes.Head());
        node->m_pObject->SetVisible(false);
        node->m_pObject->SetRender(false, true);
        node->m_pObject->StopAllUserAnimationsInstant(false);
        m_aoFreeMeshes[node->m_eMesh].InsertHead(node);
    }
}

bool AParticleSystem::DestroyModels()
{
    for (Toshi::TNodeList<AAnimatableObjectNode>::Iterator it = m_oUsedMeshes.Begin(); it != Toshi::TNodeList<AAnimatableObjectNode>::Iterator(m_oUsedMeshes.End());)
    {
        Toshi::TNodeList<AAnimatableObjectNode>::Iterator next = it;
        ++next;
        AAnimatableObjectNode* node = it.Get();
        node->m_pObject->SetVisible(false);
        node->m_pObject->SetRender(false, false);
        m_oUsedMeshes.Remove(node);
        m_aoFreeMeshes[node->m_eMesh].InsertHead(node);
        it = next;
    }
    for (int i = 0; i < 17; i++)
    {
        m_aoFreeMeshes[i].DeleteAll();
    }
    return true;
}
