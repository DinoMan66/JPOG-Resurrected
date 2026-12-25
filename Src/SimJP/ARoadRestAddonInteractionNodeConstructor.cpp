// ARoadRestAddonInteraction: a visitor rests at an addon of the road until its tiredness has gone down.
#include "ARoadAddonInteraction.h"
#include "ASteer.h"
#include "AUnitManager.h"
#include "AVisitorInterface.h"

extern float g_8c4cdc;      // how much of the value is taken away before the visitor goes on

ARoadRestAddonInteraction::ARoadRestAddonInteraction(ASteerInteractionNode* node, ASteer* steer, ARoadPoint* roadPoint, ANamedAnimation animation,
                                                     bool loop, float duration)
    : ARoadAddonInteraction(node, steer, roadPoint, animation, loop, duration)
{
    m_fTarget = static_cast<AVisitorInterface&>(steer->GetParentUnit()).m_afDrive[2];
    m_fTarget -= g_8c4cdc;
}
