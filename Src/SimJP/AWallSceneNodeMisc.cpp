// AWallSceneNode: draws all walls.
#include "AWallSceneNode.h"
#include "AParkManager.h"
#include "AWallManager.h"

bool Toshi::AWallSceneNode::Render(TScene& scene)
{
    AParkManager::GetWallManager()->RenderScene(scene);
    return TSceneObject::Render(scene);
}

bool Toshi::AWallSceneNode::Update(TScene& scene)
{
    return TSceneObject::Update(scene);
}
