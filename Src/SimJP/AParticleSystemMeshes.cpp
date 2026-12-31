// AParticleSystem: the animated models that particles are drawn with.
#include "AParticleSystem.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AInstanceNode.h"
#include "ARootTask.h"
#include "TGFXFileInstanceObject.h"
#include "TLightingNode.h"
#include "TTransformObject.h"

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

extern AApplication g_oTheApp;

// The models of each mesh hang under one of the first three scene groups of the game controller, the free ones and the
// ones in use alike
void AParticleSystem::InitModelParents()
{
    AGameController* controller = g_oTheApp.GetRootTask()->GetGameController();
    Toshi::TLightingNode* group0 = 0;
    Toshi::TLightingNode* group2 = 0;
    Toshi::TLightingNode* group1 = 0;
    if (controller != 0)
    {
        group0 = controller->GetSceneGraphGroup(0);
        group2 = controller->GetSceneGraphGroup(2);
        group1 = controller->GetSceneGraphGroup(1);
    }
    Toshi::TLightingNode* parents[17] = { group1, group1, group0, group0, group0, group0, group2, group2, group0,
                                          group0, group0, group0, group0, group0, group2, group2, group0 };
    for (int i = 0; i < 17; i++)
    {
        if (parents[i] != 0)
        {
            for (Toshi::TNodeList<AAnimatableObjectNode>::Iterator it = m_aoFreeMeshes[i].Begin(); it != m_aoFreeMeshes[i].End(); ++it)
            {
                it->m_pObject->GetModelInstance()->m_pInstanceNode->m_pParentResource = parents[i];
                if (it->m_pObject->GetModelInstance()->m_pInstanceNode->GetInstance() != 0)
                {
                    it->m_pObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetTransformObject()->SetParent(parents[i]);
                }
            }
        }
    }
    for (Toshi::TNodeList<AAnimatableObjectNode>::Iterator it = m_oUsedMeshes.Begin(); it != m_oUsedMeshes.End(); ++it)
    {
        if (parents[it->m_eMesh] != 0)
        {
            it->m_pObject->GetModelInstance()->m_pInstanceNode->m_pParentResource = parents[it->m_eMesh];
            if (it->m_pObject->GetModelInstance()->m_pInstanceNode->GetInstance() != 0)
            {
                it->m_pObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetTransformObject()->SetParent(parents[it->m_eMesh]);
            }
        }
    }
}
