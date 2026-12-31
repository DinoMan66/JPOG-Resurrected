// ASteerInteractionNode (SimJP.exe): a node that steering interactions attach to.
#ifndef ASTEERINTERACTIONNODE_H
#define ASTEERINTERACTIONNODE_H
#include "TObject.h"
#include "TNodeList.h"

class PProperties;

class ASteerInteraction;
class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ASteerInteractionNode : public Toshi::TObject, public Toshi::TNodeList<ASteerInteractionNode>::TNode
{
    TOSHI_DECLARE_CLASS(ASteerInteractionNode)

public:
    ASteerInteractionNode();


public:
    virtual ~ASteerInteractionNode();

    // virtual functions in the original vtable order
public:
    virtual bool Initialise(const PProperties* properties);
    virtual ASteerInteraction* CheckForNewInteraction(ASteer* steer);
    virtual void InteractionDestroyed(ASteerInteraction* interaction);
};

#endif
