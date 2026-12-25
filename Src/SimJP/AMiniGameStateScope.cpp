// AMiniGameState: switching the scope, which calls IsScopeZoomedIn of AMiniGameState.cpp out of line.
#include "AMiniGameState.h"

void AMiniGameState::ScopeZoomToggle()
{
    if (IsScopeZoomedIn())
    {
        SetScopeZoomLevel(0.0f, true, false);
        return;
    }
    SetScopeZoomLevel(1.0f, true, false);
}
