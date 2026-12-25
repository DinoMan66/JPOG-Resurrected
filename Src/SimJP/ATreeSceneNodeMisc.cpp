// ATreeSceneNode: draws all trees.
#include "ATreeSceneNode.h"
#include "AParkManager.h"
#include "ATreeManager.h"

bool Toshi::ATreeSceneNode::Render(TScene& scene)
{
    AParkManager::GetTreeManager()->RenderScene(scene);
    return TSceneObject::Render(scene);
}

bool Toshi::ATreeSceneNode::Update(TScene& scene)
{
    return TSceneObject::Update(scene);
}
