// ARoadPairInteraction (SimJP.exe): the constructor.
#include "ARoadPairInteraction.h"

ARoadPairInteraction::ARoadPairInteraction(ASteerInteractionNode* node, ASteer* first, ASteer* second)
    : ASteerInteraction(node, first), m_iState(0), m_unk28(0), m_unk2C(0)
{
}
