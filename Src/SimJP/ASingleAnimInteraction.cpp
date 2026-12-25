// ASingleAnimInteraction: a unit plays one animation.
#include "ASteerInteractions.h"

void ASingleAnimInteraction::CancelInteraction(ASteer* steer)
{
    m_iState = 2;
    m_unk2C = 0.0f;
    ASteerInteraction::CancelInteraction(steer);
}

ASingleAnimInteraction::~ASingleAnimInteraction()
{
}
