// AMailReadingState: new mail arrives while it is open.
#include "AStateClasses.h"
#include "AParkEventSystem.h"

bool AMailReadingState::OnParkEventArrival(AMailReadingState* state, AParkEventSystem*, AParkEvent*)
{
    AParkEventSystem::GetParkEventSystem();
    state->UpdateMessage();
    return true;
}
