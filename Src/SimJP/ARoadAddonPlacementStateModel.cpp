// ARoadAddonPlacementState: construction and the model that follows the mouse pointer.
#include "ARoadAddonPlacementState.h"
#include "TGFXFileInstanceObject.h"
#include "AInstanceNode.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AModelRepos.h"
#include "ARoadAddonType.h"
#include "ARoadNetwork.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TLightingNode.h"

extern AApplication g_oTheApp;

ARoadAddonPlacementState::ARoadAddonPlacementState(const char* modelName)
    : ABuildPlacementState(modelName), m_pModel(0), m_bUnk144(false), m_iAddonType(-1), m_unk14C(0)
{
    m_iAddonType = ARoadNetwork::GetRoadNetwork()->GetRoadAddonTypeIndexForModel(modelName);
}

void ARoadAddonPlacementState::LoadModel()
{
    AModelRepos* repos = g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos();
    Toshi::TLightingNode* sceneGroup = g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(8);
    AModel* model = ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(m_iAddonType)->GetModelFile();
    m_pModel = repos->InstantiateModel(model, sceneGroup);
    m_pModel = repos->InstantiateVisibleModel(m_pModel);
    SetModelVisible(false, true);
}

void ARoadAddonPlacementState::SetModelVisible(bool visible, bool force)
{
    if (visible != m_bUnk144 || force)
    {
        m_bUnk144 = visible;
        if (m_pModel)
        {
            AModelRepos* modelRepos = g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos();
            if (m_bUnk144)
            {
                m_pModel = modelRepos->InstantiateVisibleModel(m_pModel);
                m_pModel->GetInstance()->SetVisible(true);
            }
            else
            {
                m_pModel->GetInstance()->SetVisible(false);
                m_pModel = modelRepos->RemoveInvisibleModel(m_pModel);
            }
        }
    }
}
