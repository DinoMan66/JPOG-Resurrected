// ADefaultState: the state used while nothing else is going on.
#include "ADefaultState.h"
#include "TNewDelete.h"

extern bool g_83f2e0;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADefaultState)

void ADefaultState::ChangeCameraOnActivate(bool change)
{
    sm_bChangeCameraOnActivate = change;
}

bool ADefaultState::sm_bChangeCameraOnActivate;

bool __stdcall ADefaultState::GetChangeCameraOnActivate()
{
    return g_83f2e0;
}

bool __stdcall ADefaultState::OnParkEvent(ADefaultState* self, AParkEventSystem* sender, AParkEvent* event)
{
    self->UpdateSelectedUnit();
    return true;
}
