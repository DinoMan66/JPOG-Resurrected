// ASteerInteraction (SimJP.exe): an interaction that takes over a unit's steering for a while.
#include "ASteerInteractions.h"
#include "ASteerInteractionNode.h"
#include "ASteer.h"

ASteerInteraction::ASteerInteraction(ASteerInteractionNode* node, ASteer* steer)
{
    m_pNode = node;
}

ASteerInteraction::~ASteerInteraction()
{
    if (m_pNode != 0)
    {
        m_pNode->InteractionDestroyed(this);
    }
}

void ASteerInteraction::CancelInteraction(ASteer* steer)
{
    steer->CancelSteerInteraction();
}
