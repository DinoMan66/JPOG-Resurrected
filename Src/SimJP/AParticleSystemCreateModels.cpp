// AParticleSystem::CreateModels: the animated models that particles are drawn with.
#include "AParticleSystem.h"
#include "AAnimatableObject.h"
#include "AAnimatableObjectCreateData.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TLightingNode.h"
#include "TNewDelete.h"

#include <string.h>

extern AApplication g_oTheApp;

// Brings the number of free models of each mesh to the number asked for (m_aiNumMeshes)
bool AParticleSystem::CreateModels()
{
    // The scene group that the models of each mesh hang under, see InitModelParents. The last three have none here
    Toshi::TLightingNode* parents[17];
    memset(parents, 0, sizeof(parents));
    AAnimatableObjectCreateData createData;
    Toshi::TCString names[17] = {
        "Data/Models/bird02",
        "Data/Models/fish",
        "Data/Models/object01",
        "Data/Models/object02",
        "Data/Models/object03",
        "Data/Models/object04",
        "Data/Models/object05",
        "Data/Models/object06",
        "Data/Models/object07",
        "Data/Models/object08",
        "Data/Models/object09",
        "Data/Models/object10",
        "Data/Models/object11",
        "Data/Models/object12",
        "Data/Models/object14",
        "Data/Models/object15",
        "Data/Models/GunShell"
    };
    bool updateModels[17] = { true, true };     // only the bird and the fish move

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
    parents[0] = group1;
    parents[1] = group1;
    parents[2] = group0;
    parents[3] = group0;
    parents[4] = group0;
    parents[5] = group0;
    parents[6] = group2;
    parents[7] = group2;
    parents[8] = group0;
    parents[9] = group0;
    parents[10] = group0;
    parents[11] = group0;
    parents[12] = group0;
    parents[13] = group0;

    for (int i = 0; i < 17; i++)
    {
        if (m_aoFreeMeshes[i].Count() > m_aiNumMeshes[i])
        {
            while (m_aoFreeMeshes[i].Count() > m_aiNumMeshes[i])
            {
                delete m_aoFreeMeshes[i].RemoveHead();
            }
        }
        else
        {
            createData.SetModelName(names[i]);
            for (int j = m_aoFreeMeshes[i].Count(); j < m_aiNumMeshes[i]; j++)
            {
                AAnimatableObjectNode* node = new AAnimatableObjectNode;
                node->m_eMesh = i;
                node->m_pObject = new AAnimatableObject();
                createData.m_eFadeType = static_cast<AFadeDist::Type>(4);
                node->m_pObject->Create(createData, parents[i]);
                node->m_pObject->SetVisible(false);
                node->m_pObject->SetRender(false, false);
                node->m_pObject->SetAutoBlend(false);
                g_oTheApp.GetRootTask()->GetAnimationSystem()->SetUpdateModel(node->m_pObject->GetModelInstance(), updateModels[i]);
                m_aoFreeMeshes[i].InsertTail(node);
            }
        }
    }
    return true;
}
