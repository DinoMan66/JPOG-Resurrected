// ASteerInteractionNode (SimJP.exe): a node that steering interactions attach to.
#ifndef ASTEERINTERACTIONNODE_H
#define ASTEERINTERACTIONNODE_H
#include "TObject.h"

class PProperties;

class ASteerInteraction;
class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class ASteerInteractionNode : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerInteractionNode)

public:
    virtual void InteractionDestroyed(ASteerInteraction* interaction);
    virtual ASteerInteraction* CheckForNewInteraction(ASteer* steer);
    virtual bool Initialise(const PProperties* properties);

public:
    virtual ~ASteerInteractionNode();
};

#endif
