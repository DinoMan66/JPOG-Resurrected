// ARoadPairInteractionNode: small functions.
#include "ASteerInteractions.h"

bool ARoadPairInteractionNode::Initialise(const PProperties* properties)
{
    bool initialised = AVisitorInteractionNode::Initialise(properties);
    m_aoFirstAnimations[0].Initialise("spcl_h_gr1");
    m_aoSecondAnimations[0].Initialise("spcl_h_gr2");
    m_aoFirstAnimations[1].Initialise("spcl_s_gr1");
    m_aoSecondAnimations[1].Initialise("spcl_s_gr2");
    return initialised;
}
