// ABuildingAnimationSystem: moves the buildings that are being placed or removed.
#include "ARegisteredClasses.h"
#include "AUnitBuilding.h"
#include "AAnimatableObject.h"
#include "ASteer.h"

void ABuildingAnimationSystem::AddBuilding(AUnitBuilding* building, BUILDINGANIM animation)
{
    AnimationNode* node = m_oFreeNodes.RemoveHead();
    if (node)
    {
        node->m_oBuilding = building->m_oProxy;
        node->m_eAnimation = animation;
        node->m_fTime = 0.0f;
        m_oActiveNodes.InsertTail(node);
        if (animation == 0)
        {
            for (Toshi::TQList<ATreeManager::ATreeNode>::Iterator it = building->m_oTrees.Begin(); it != Toshi::TQList<ATreeManager::ATreeNode>::Iterator(building->m_oTrees.End()); ++it)
            {
                it->m_fUnk24 = 1.0f;
            }
        }
    }
}

void ABuildingAnimationSystem::RemoveAllAnims()
{
    Toshi::TVector3 scale(1.0f, 1.0f, 1.0f);
    for (Toshi::TNodeList<AnimationNode>::Iterator it = m_oActiveNodes.Begin(); it != Toshi::TNodeList<AnimationNode>::Iterator(m_oActiveNodes.End());)
    {
        AnimationNode* node = it.Get();
        ++it;
        AUnit* unit = AUnit::GetUnitFromProxy(node->m_oBuilding);
        if (unit)
        {
            AAnimatableObject* model = static_cast<AVisibleUnit*>(unit)->GetAnimatableObject();
            model->SetTranslateDirect(unit->GetSteer().GetPosition());
            static_cast<AVisibleUnit*>(unit)->GetAnimatableObject()->SetScaleDirect(scale);
        }
        m_oFreeNodes.InsertHead(m_oActiveNodes.Remove(node));
    }
}

ABuildingAnimationSystem::ABuildingAnimationSystem()
{
    for (int i = 0; i < 20; i++)
    {
        AnimationNode* node = new AnimationNode;
        node->m_oBuilding = 0;
        node->m_eAnimation = static_cast<BUILDINGANIM>(0);
        node->m_fTime = 0.0f;
        m_oFreeNodes.InsertHead(node);
    }
}
