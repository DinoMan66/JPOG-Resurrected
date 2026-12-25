// ATreeSceneNode (SimJP.exe): the scene object that draws the trees.
#ifndef ATREESCENENODE_H
#define ATREESCENENODE_H
#include "TObject.h"
#include "TSceneObject.h"

namespace Toshi
{
class ATreeSceneNode : public TSceneObject
{
    TOSHI_DECLARE_CLASS(ATreeSceneNode)

public:
    ATreeSceneNode();
    virtual ~ATreeSceneNode();
    virtual bool Render(TScene& scene);
    virtual bool Update(TScene& scene);
};
}

#endif
