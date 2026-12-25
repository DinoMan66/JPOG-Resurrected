// ASteerInteractionManager: looking for a new interaction.
#include "ASteerInteractions.h"
#include "ASteer.h"
#include "TNewDelete.h"

ASteerInteractionManager::ASteerInteractionManager()
    : m_unk14(0.0f), m_unk18(0.0f)
{
}

bool ASteerInteractionManager::CheckForNewInteractionAtRoadPoint(ASteer* steer)
{
    return CheckForNewInteractionAux(m_oRoadPointNodes, steer);
}
