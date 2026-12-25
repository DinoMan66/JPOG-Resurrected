// ASteerInteractionNode: a node that steering interactions attach to.
#include "ASteerInteractionNode.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASteerInteractionNode)

void ASteerInteractionNode::InteractionDestroyed(ASteerInteraction* interaction)
{
}

ASteerInteraction* ASteerInteractionNode::CheckForNewInteraction(ASteer* steer)
{
    return 0;
}

bool ASteerInteractionNode::Initialise(const PProperties* properties)
{
    return false;
}

ASteerInteractionNode::~ASteerInteractionNode()
{
}
