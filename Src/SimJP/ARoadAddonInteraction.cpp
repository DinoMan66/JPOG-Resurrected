// ARoadAddonInteraction: the steering interaction with a road add-on.
#include "ARoadAddonInteraction.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadAddonInteraction)

bool ARoadAddonInteraction::IsFinished(ASteer* steer)
{
    return m_iState == 2;
}
