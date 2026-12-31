// ARoadPairInteraction (SimJP.exe): the constructor.
#include "ARoadPairInteraction.h"
#include "ASteer.h"

ARoadPairInteraction::ARoadPairInteraction(ASteerInteractionNode* node, ASteer* first, ASteer* second)
    : ASteerInteraction(node, first), m_iState(0)
{
}

// Both units meet halfway.  Fails when the second one is busy with another interaction
bool ARoadPairInteraction::Create(ASteer* first, ASteer* second, const ANamedAnimation& firstAnimation, const ANamedAnimation& secondAnimation)
{
    Toshi::TVector3 firstPosition;
    Toshi::TVector3 secondPosition;
    first->GetPosition(firstPosition);
    second->GetPosition(secondPosition);
    Toshi::TVector3 middle = firstPosition + secondPosition;
    middle.Multiply(0.5f);
    bool assigned = second->AssignSteerInteraction(this);
    if (!assigned)
    {
        return false;
    }
    ASteerKinematics* firstKinematics = first->GetSteerKinematics();
    ASteerKinematics* secondKinematics = second->GetSteerKinematics();
    firstKinematics->CancelSeekConstant();
    secondKinematics->CancelSeekConstant();
    firstKinematics->SetSeekOffset(0);
    secondKinematics->SetSeekOffset(0);
    firstKinematics->SetSeekConstant(middle);
    secondKinematics->SetSeekConstant(middle);
    first->SetDesiredSpeed(first->GetSpeedFromModifier(first->GetSpeedModifier()));
    second->SetDesiredSpeed(second->GetSpeedFromModifier(second->GetSpeedModifier()));
    m_oFirstAnimation = firstAnimation;
    m_oSecondAnimation = secondAnimation;
    m_pFirstUnit = first->GetParentUnit().m_oProxy;
    m_pSecondUnit = second->GetParentUnit().m_oProxy;
    return assigned;
}
