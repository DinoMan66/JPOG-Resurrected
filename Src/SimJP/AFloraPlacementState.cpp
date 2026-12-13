// AFloraPlacementState: the state in which the player plants trees.
#include "AFloraPlacementState.h"
#include "TNewDelete.h"

extern bool g_84e550;

TOSHI_DEFINE_CLASS_FUNCTIONS(AFloraPlacementState)

void AFloraPlacementState::ResetPlacedFlag()
{
    g_84e550 = false;
}

bool __stdcall AFloraPlacementState::TreesPlaced()
{
    return g_84e550;
}

void AFloraPlacementState::OnRemoval()
{
    AGameState::OnRemoval();
}
