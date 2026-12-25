// ASteerInteraction: small functions.
#include "ASteerInteractions.h"

bool ASteerInteraction::UpdateCheckFinished(float deltaTime, ASteer* steer)
{
    if (IsFinished(steer))
    {
        CancelInteraction(steer);
        return true;
    }
    Update(deltaTime, steer);
    return false;
}
