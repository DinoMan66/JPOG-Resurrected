// ASteerInteractionManager: asking every node for an interaction.
#include "ASteerInteractions.h"
#include "ASteer.h"
#include "TNewDelete.h"

bool ASteerInteractionManager::CheckForNewInteractionAux(Toshi::TNodeList<ASteerInteractionNode>& nodes, ASteer* steer)
{
    for (Toshi::TNodeList<ASteerInteractionNode>::Iterator it = nodes.Begin(); it != nodes.End(); ++it)
    {
        ASteerInteraction* interaction = it->CheckForNewInteraction(steer);
        if (interaction != 0)
        {
            if (!steer->AssignSteerInteraction(interaction))
            {
                delete interaction;
                return false;
            }
            return true;
        }
    }
    return false;
}
