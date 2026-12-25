// ARoadAddonInteraction (SimJP.exe): the constructor.
#include "ARoadAddonInteraction.h"
#include "ARoadPoint.h"
#include "ASteer.h"

ARoadAddonInteraction::ARoadAddonInteraction(ASteerInteractionNode* node, ASteer* steer, ARoadPoint* roadPoint, ANamedAnimation animation, bool loop,
                                             float forwardStopDist)
    : ASteerInteraction(node, steer), m_oAnimation(animation), m_bLoop(loop)
{
    roadPoint->DetermineCurrentAddonActualPosition(m_oPosition, m_oFacing);
    Toshi::TVector3 offset;
    offset = m_oFacing;
    offset.Multiply(forwardStopDist);
    m_oPosition.Add(offset);
    ASteerKinematics* kinematics = steer->GetSteerKinematics();
    kinematics->CancelSeekConstant();
    kinematics->SetSeekOffset(0.0f);
    kinematics->SetSeekConstant(m_oPosition);
    m_iState = 0;
}
