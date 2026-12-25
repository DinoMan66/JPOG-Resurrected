// ARoadRestAddonInteractionNode: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASteerInteractions.h"
#include "AUnitFactoryUnitType.h"

bool ARoadRestAddonInteractionNode::Initialise(const PProperties* properties)
{
    Toshi::TPCString animation;
    if (AUnitFactoryUnitType::GetUnitAttribute(animation, "Animation", properties))
    {
        m_oAnimation.Initialise(animation->GetString(0));
    }
    m_fForwardStopDist = 0.5f;
    AUnitFactoryUnitType::GetUnitAttribute(m_fForwardStopDist, "ForwardStopDist", properties);
    return true;
}
