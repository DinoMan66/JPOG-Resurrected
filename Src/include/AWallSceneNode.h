// AWallSceneNode (SimJP.exe): the scene object that draws the walls.
#ifndef AWALLSCENENODE_H
#define AWALLSCENENODE_H
#include "TObject.h"
#include "TSceneObject.h"

namespace Toshi
{
class AWallSceneNode : public TSceneObject
{
    TOSHI_DECLARE_CLASS(AWallSceneNode)

public:
    AWallSceneNode();
    virtual ~AWallSceneNode();
    virtual bool Render(TScene& scene);
    virtual bool Update(TScene& scene);
};
}

#endif
