// ARoadPairInteraction: the steering interaction with a pair of road points.
#include "ARoadPairInteraction.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadPairInteraction)

bool ARoadPairInteraction::IsFinished(ASteer* steer)
{
    return m_iState == 2;
}

void ARoadPairInteraction::CancelInteraction(ASteer* steer)
{
    m_iState = 2;
    ASteerInteraction::CancelInteraction(steer);
}
