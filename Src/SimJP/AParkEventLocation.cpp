// AParkEventLocation: a park event at a place.
#include "AParkEventLocation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkEventLocation)

bool AParkEventLocation::CanDoAction(AParkEvent::ActionType& type)
{
    type = m_eActionType;
    return true;
}
