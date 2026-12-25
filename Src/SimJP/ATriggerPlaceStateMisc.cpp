// ATriggerPlaceState: the decals and the meshes of the triggers.
#include "AStateClasses.h"

void ATriggerPlaceState::Render()
{
    if (!m_bRedraw)
    {
        return;
    }
    if (m_eState == PLACESTATE_VIEW)
    {
        RenderViewedTrigger();
    }
    else
    {
        RenderPlacingTrigger();
    }
    m_bRedraw = false;
}
