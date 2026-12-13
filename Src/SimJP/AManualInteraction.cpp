// AManualInteraction: an interaction driven by hand.
#include "AManualInteraction.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AManualInteraction)

void AManualInteraction::SetFinished()
{
    m_bFinished = true;
}

void AManualInteraction::Update(float deltaTime, ASteer* steer)
{
}

void AManualInteraction::CancelInteraction(ASteer* steer)
{
    m_bFinished = true;
    ASteerInteraction::CancelInteraction(steer);
}
