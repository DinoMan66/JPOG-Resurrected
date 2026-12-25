// AManualInteraction: an interaction driven by hand.
#include "AManualInteraction.h"
#include "TNewDelete.h"
#include "ASteer.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AManualInteraction)

AManualInteraction::AManualInteraction(ASteer* steer) : ASteerInteraction(0, steer)
{
    m_bFinished = false;
    steer->GetSteerKinematics()->SetDesiredSpeed(0.0f);
}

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

bool AManualInteraction::IsFinished(ASteer* steer)
{
    if (steer->GetCurrentSteerInteraction() != 0)
    {
        return m_bFinished;
    }
    m_bFinished = true;
    return true;
}

AManualInteraction::~AManualInteraction()
{
}
