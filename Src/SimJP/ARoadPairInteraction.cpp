// ARoadPairInteraction: the steering interaction with a pair of road points.
#include "ARoadPairInteraction.h"
#include "ASteer.h"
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

// Units that are still busy with this interaction are released
ARoadPairInteraction::~ARoadPairInteraction()
{
    AUnit* unit = AUnit::GetUnitFromProxy(m_pFirstUnit);
    if (unit != 0)
    {
        ASteer* steer = unit->GetSteerPointer();
        if (steer->GetCurrentSteerInteraction() == this)
        {
            steer->CancelSteerInteraction();
        }
    }
    unit = AUnit::GetUnitFromProxy(m_pSecondUnit);
    if (unit != 0)
    {
        ASteer* steer = unit->GetSteerPointer();
        if (steer->GetCurrentSteerInteraction() == this)
        {
            steer->CancelSteerInteraction();
        }
    }
}
